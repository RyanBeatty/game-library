#ifndef UNITY_BUILD
#include "game.h"

#include <dirent.h>
#include <platform.h>
#include <shared.h>

#include "base.h"
#include "core.c"
#include "glad.h"
#endif

// This file should really only contain the interface the game needs to implement for the platform layer to call the
// game (plus helpers)

// static i32 FD;

static i32 ComputeRenderToScreenScale(Vec2 render_dims, iVec2 screen_dims) {
    i32 width_scale = screen_dims.x / render_dims.x;
    i32 height_scale = screen_dims.y / render_dims.y;
    Assert(width_scale == height_scale);
    return width_scale;
}

void GameInit(GameMemory* memory, iVec2 screen_dims, i32 target_fps) {
    GameState* gstate = &GState;
    TestL();

    memset(gstate, 0, sizeof(GameState));

    Assert(!memory->game_is_initialized);
    memory->game_is_initialized = true;

    XorShift64Seed(20250920);

    // Initialize dyanmic memory pool.
    gstate->perm = memory->game_memory;
    byte* temp_buffer = New(&gstate->perm, GB(1), byte);
    gstate->temp = NewArena(temp_buffer, GB(1));

    gstate->render_dims = Vec2Lit(640, 360);
    gstate->render_to_screen_scale = ComputeRenderToScreenScale(gstate->render_dims, screen_dims);

    gstate->target_fps = target_fps;
    gstate->fixed_dt = Hz((f64)2.0 * (f64)gstate->target_fps);

    InitFonts(gstate->render_to_screen_scale);
    ParticleSystemInit(&gstate->perm);

    {
        Arena render_state_arena = NewSubArena(&gstate->perm, MB(1));
        RenderStateInit(&render_state_arena, screen_dims);
        Arena render_data_arena = NewSubArena(&gstate->perm, MB(10));
        RenderDataInit(&render_data_arena);
    }

    LoadSounds();

    {
        // glEnable(GL_DEPTH_TEST);

        // Allow blending to support drawing textures with transparency.
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }

    // Register scenes.
    {
        u32 idx = 0;
        gstate->scenefuncs[SCENE_MAIN] = SceneMainTick;
        Assert(SCENE_COUNT < MAX_SCENES);
        gstate->scenefuncssize = idx;
    }
    GameStateLoadScene(gstate, SCENE_MAIN);

    // Camera and proj init
    {
        gstate->camera.up = Vec3Lit(0.0f, 1.0f, 0.0f);
        gstate->camera.eye = Vec3Lit(0.0f, 0.0f, 10.0f);

        // The projection that the game should render to. Maps logical world units onto the edges of the viewport (which
        // will upscale naturally to the size of the viewport)
        {
            Vec2 half_render_dims = Vec2Scale(gstate->render_dims, 0.5f);
            gstate->world_proj = Mat4Ortho(-half_render_dims.x, half_render_dims.x, -half_render_dims.y,
                                           half_render_dims.y, -100.0f, 100.0f);
        }
    }

    UIStateInit(&gstate->perm);

    {
        SceneMemory* scene_memory = &gstate->scene_memory;
        scene_memory->initialized = false;
        scene_memory->cap = MB(8);
        scene_memory->memory = New(&gstate->perm, scene_memory->cap, byte);
    }

    // FD = open("frame_updates.tx", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    // Assert(FD != -1);
}

void MapPlatformToGameInput(PlatformInput* platform_input, GameInput* game_input) {
    static GameButtonType GBUTTON_TO_KEY[] = {
        [GB_ACTION_DOWN] = LKEY_LBUTTON,
        [GB_QUIT] = LKEY_ESCAPE,
    };

    PlatformControllerState* pcontroller = &platform_input->controllers[0];
    GameControllerState* gcontroller = &game_input->controllers[0];

    for (isize i = 0; i < ArraySizeOf(GBUTTON_TO_KEY); ++i) {
        GameButtonType game_button_type = (GameButtonType)i;
        PlatformButtonState* pbutton = &pcontroller->buttons[GBUTTON_TO_KEY[game_button_type]];
        GameButtonState* gbutton = &gcontroller->buttons[game_button_type];
        gbutton->down = pbutton->ended_down;
        gbutton->pressed = !pbutton->ended_down && pbutton->half_transitions >= 1;
    }

    gcontroller->cursor_pos = pcontroller->cursor_pos_screen;
    gcontroller->cursor_pos_world = GameScreenToWorld2D(gcontroller->cursor_pos);
}

bool GameTick(GameMemory* memory, PlatformInput* platform_input, f64 dt) {
    GameState* gstate = &GState;

    PLATFORM = memory->platform;

    // Back hacky but thinks makes the most sense to have the game take the raw input and map it to the game semantic
    // input itself.
    GameInput input_value = {0};
    MapPlatformToGameInput(platform_input, &input_value);
    GameInput* input = &input_value;

    bool running = !input->controllers[0].action_quit.down;

    if (!memory->game_is_initialized) {
        GameInit(memory, platform_input->screen_dims, platform_input->target_fps);
    }

    gstate->screen_dims = platform_input->screen_dims;
    i32 render_to_screen_scale = ComputeRenderToScreenScale(gstate->render_dims, gstate->screen_dims);
    Assert(render_to_screen_scale == gstate->render_to_screen_scale);
    gstate->render_to_screen_scale = render_to_screen_scale;

    gstate->timer += dt;

    // Important this happens before the scene tick as we set init=false here and need to make sure the first
    // tick of the scene is with init=false.
    if (gstate->nextsceneid != gstate->sceneid) {
        GameStateLoadScene(gstate, gstate->nextsceneid);
    }

    {
        gstate->update = false;
        gstate->render = false;
        gstate->accumulated_time += dt;

        // This is a follow up to the zeroing input hack we do in the update loop. Need to pass in original input
        // to render frame because interactive UI component logic lives in render step for the time being.
        // TODO: Ideally this goes away either when we back out the zeroing hack in the update step or UI component
        // response logic is moved into update loop (requires some sort of state tracking to then be able to
        // draw the UI components in the render step)
        GameInput orig_input = *input;

        // Useful for debugging frame timing hitches.
        i32 update_tick_count = 0;

        // https://medium.com/%40tglaiel/how-to-make-your-game-run-at-60fps-24c61210fe75
        // https://gameprogrammingpatterns.com/game-loop.html#play-catch-up
        while (gstate->accumulated_time >= gstate->fixed_dt) {
            ++update_tick_count;

            // Update simulation with fixed delta time.
            gstate->update = true;
            gstate->dt = gstate->fixed_dt;
            gstate->scenefuncs[gstate->sceneid](gstate, input);
            gstate->init = false;
            gstate->accumulated_time -= gstate->fixed_dt;

            // Zero out the gameinput for subsequent simulation frames. We only want on button first down or first up
            // events to fire on a single frame which means that only one sim frame can see that button state. We keep
            // the button ended down flags so that "on button held" type logic still works.
            for (isize i = 0; i < ArraySizeOf(input->controllers); ++i) {
                for (isize j = 0; j < ArraySizeOf(input->controllers[i].buttons); ++j) {
                    input->controllers[i].buttons[j].pressed = false;
                }

                for (isize j = 0; j < ArraySizeOf(input->controllers[i].moves); ++j) {
                    input->controllers[i].moves[j].pressed = false;
                }
            }

            DeactivateEntities();
        }

        gstate->update_ticks_this_frame = update_tick_count;

        // Render
        // Potentially we might want to interpolate here, but seems complicated.
        // Potentially we want to set to raw dt (dt) or fixed_dt for shaders.
        gstate->dt = 0.0f;
        gstate->update = false;
        gstate->render = true;
        gstate->scenefuncs[gstate->sceneid](gstate, &orig_input);
        gstate->init = false;

        // char _buffer[256] = {0};
        // snprintf(_buffer, sizeof(_buffer) - 1, "%d\n", update_tick_count);
        // write(FD, _buffer, strlen(_buffer));
        if (false) {
            PLATFORM.Log(LLOG_WARN, "Simulated %d times for frame %d", update_tick_count, gstate->nframe);
        }
    }

    ++gstate->nframe;

    return running;
}
