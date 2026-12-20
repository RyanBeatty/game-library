#ifndef UNITY_BUILD
#include <platform.h>
#include <shared.h>

#include "base.h"
#include "game.h"
#endif

typedef struct {
} SceneState;

static void SceneMainTick(GameState* gstate, GameInput* input) {
    static i32 SCORE = 0;
    static i32 HIGH_SCORE = 0;
    static PlayingPhase PLAYING_PHASE = PP_PLAYING;
    static PlayingPhase PLAYING_PHASE_TO_BE = PP_PLAYING;

    f64 dt = gstate->dt;

    GameControllerState* controller = GetController(input, 0);

    SceneState* sstate = (SceneState*)gstate->scene_memory.memory;

    if (gstate->init) {
        Assert(!gstate->scene_memory.initialized);
        gstate->scene_memory.initialized = true;

        gstate->phase = GP_START_SCREEN;
    }
    Assert(gstate->scene_memory.initialized);

    if (gstate->update) {
        // GamePhaseChange
        {
            if (gstate->phase_to_be != gstate->phase) {
                switch (gstate->phase_to_be) {
                    case GP_START_SCREEN: {
                        break;
                    }
                    case GP_NEW_GAME: {
                        break;
                    }
                    case GP_GAME_OVER: {
                        HIGH_SCORE = i32max(HIGH_SCORE, SCORE);
                        PLATFORM.PlaySound(GetSound(SOUND_LOSE_GAME), 0);
                        break;
                    }
                    case GP_PLAYING: {
                        break;
                    }
                    default: {
                        PLATFORM.Log(LLOG_ERROR, "Unknown phase change phase: %d", gstate->phase_to_be);
                        Assert(0);
                    }
                }
                gstate->phase = gstate->phase_to_be;
            }
            gstate->phase_to_be = gstate->phase;
        }

        switch (gstate->phase) {
            case GP_PLAYING: {
                {
                    if (PLAYING_PHASE_TO_BE != PLAYING_PHASE) {
                        switch (PLAYING_PHASE_TO_BE) {
                            case PP_PLAYING: {
                                break;
                            }
                            case PP_PRESSED: {
                                break;
                            }
                            default: {
                                PLATFORM.Log(LLOG_ERROR, "Unknown playing phase: %d", PLAYING_PHASE_TO_BE);
                                Assert(0);
                            }
                        }
                        PLAYING_PHASE = PLAYING_PHASE_TO_BE;
                    }
                    PLAYING_PHASE_TO_BE = PLAYING_PHASE;
                }

                switch (PLAYING_PHASE) {
                    case PP_PLAYING: {
                        break;
                    }
                    case PP_PRESSED: {
                        break;
                    }
                    default: {
                        PLATFORM.Log(LLOG_ERROR, "Unknown playing phase: %d", PLAYING_PHASE_TO_BE);
                        Assert(0);
                    }
                }

                break;
            }
            case GP_NEW_GAME: {
                gstate->phase_to_be = GP_PLAYING;
                break;
            }
            case GP_START_SCREEN: {
                if (controller->action_down.pressed) {
                    gstate->phase_to_be = GP_NEW_GAME;
                    // PLATFORM.PlaySound(GetSound(SOUND_UI_BUTTON_CLICK), 0);
                }
                break;
            }
            case GP_GAME_OVER: {
                if (controller->action_down.pressed) {
                    gstate->phase_to_be = GP_START_SCREEN;
                }
                break;
            }
            default: {
                Assert(0);
            }
        }

        // PopNumberPoolTick(&gstate->numbers, dt);
        // ParticleSystemTick(dt);
    }

    if (gstate->render) {
        Render(dt, gstate->screen_dims) {
            // Entities/Game World
            {
                RenderPassLoadAction load_action = DefaultLoadAction();
                load_action.clear_color = GetColor(COLOR_BACKGROUND);
                load_action.clear_color_flag = true;
                BeginShaderPass(GetDefaultShader(), load_action, CameraGetViewMat(gstate->camera), gstate->world_proj,
                                GetDefaultRenderTarget());

                switch (gstate->phase) {
                    case GP_PLAYING: {
                        break;
                    }
                    // Intentional fallthrough
                    case GP_NEW_GAME:
                    case GP_START_SCREEN: {
                        break;
                    }
                    case GP_GAME_OVER: {
                        break;
                    }
                    default: {
                        Assert(0);
                    }
                }

                PopNumberPoolDraw(&gstate->numbers);
                ParticleSystemDraw();
                EndShaderPass();
            }

            // HUD // Camera independent
            {
                RenderPassLoadAction load_action = DefaultLoadAction();
                load_action.clear_color_flag = false;
                BeginShaderPass(GetDefaultShader(), load_action, Mat4Identity(), gstate->world_proj,
                                GetDefaultRenderTarget());

                switch (gstate->phase) {
                    case GP_PLAYING: {
                        break;
                    }
                    // Intentional fallthrough
                    case GP_NEW_GAME:
                    case GP_START_SCREEN: {
                        TextBox textbox =
                            LFontMeasureStr8Quad(GetLFontClosest(12.0f), Str8Lit("Press [SPACE] To Start"));
                        DrawTextBox(&textbox, Vec2Lit(0, 0), GetColor(COLOR_UI_TEXT), TEXT_ALIGN_CENTER);
                        break;
                    }
                    case GP_GAME_OVER: {
                        TextBox textbox = LFontMeasureStr8Quad(GetLFontClosest(12.0f), Str8Lit("GAME OVER"));
                        DrawTextBox(&textbox, Vec2Lit(0, 0), GetColor(COLOR_UI_TEXT), TEXT_ALIGN_CENTER);
                        break;
                    }
                    default: {
                        Assert(0);
                    }
                }

                Vec4 font_color = GetColor(COLOR_UI_TEXT);

                {
                    {
                        f32 x = -0.5f * gstate->render_dims.x + 5.0f;
                        f32 y = 0.5f * gstate->render_dims.y - 15.0f;
                        f32 y_padding = 2.0f;

                        {
                            Str8 text = Str8F(&gstate->temp, "Score: %d", SCORE);
                            TextBox textbox = LFontMeasureStr8Quad(GetLFontClosest(12.0f), text);
                            DrawTextBox(&textbox, Vec2Lit(x, y), font_color, TEXT_ALIGN_LEFT);

                            y -= AABB2DHeight(textbox.aabb) + y_padding;
                        }
                    }

                    {
                        Str8 text = Str8F(&gstate->temp, "High Score: %d", HIGH_SCORE);
                        TextBox textbox = LFontMeasureStr8Quad(GetLFontClosest(12.0f), text);
                        DrawTextBox(&textbox,
                                    Vec2Lit(0.5f * gstate->render_dims.x - 80.0f, 0.5f * gstate->render_dims.y - 15.0f),
                                    font_color, TEXT_ALIGN_CENTER);
                    }
                }

                EndShaderPass();
            }

            // Draw the texture framebuffer to screen quad.
            {
                // We aren't specifying a view or proj matrix, since we are specifying the coordinates in clip space
                // directly.
                Mat4 view = Mat4Identity();
                Mat4 proj = Mat4Identity();
                RenderPassLoadAction load_action = {
                    .clear_color = Vec4Lit(1.0f, 1.0f, 1.0f, 1.0f),
                    .clear_color_flag = true,
                    .depth_test = false,
                };
                BeginShaderPass(GetEffectsShader(), load_action, view, proj, GetScreenRenderTarget());

                // DrawCmd* cmd = AddDrawMeshCmd();
                // // DrawMeshCmdInit(cmd);
                // cmd->meshcmd.meshid = GetMesh(M_QUAD);
                // // Since we only set a scale matrix, essentially we are specifying this quad in clip space. since the
                // // quad is from -0.5, 0.5, we mult by 2 to get -1, 1 so we cover the entire screen.
                // cmd->meshcmd.modelm = Mat4ScaleV(Vec3Lit(2.0f, 2.0f, 1.0f));
                // // cmd->meshcmd.color = LRED;  // For debug.
                // RenderTarget game_target = GetDefaultRenderTarget();
                // cmd->meshcmd.tx.id = game_target.txid;
                // cmd->meshcmd.tx.width = game_target.width;
                // cmd->meshcmd.tx.height = game_target.height;

                RenderTarget game_target = GetDefaultRenderTarget();
                LTexture game_texture = {
                    .id = game_target.txid, .width = game_texture.width, .height = game_target.height};
                // Since we only set a scale matrix, essentially we are specifying this quad in clip space. since the
                // quad is from -0.5, 0.5, we mult by 2 to get -1, 1 so we cover the entire screen.
                // iirc this is specific to how this effects shader works.
                DrawLTextureProUV(game_texture, Vec2Zero(), Vec2Lit(1.0f, 1.0f), Vec2Zero(), Vec2Lit(2.0f, 2.0f), 0.0f,
                                  LCLEAR);

                EndShaderPass();
            }
        }
    }

    // Tick Cleanup
    PopNumberPoolCleanup(&gstate->numbers);
    ParticleSystemCleanup();
}