# Thanks to Job Vranish (https://spin.atomicobject.com/2016/08/26/makefile-c-projects/)
TARGET_EXEC := main

IS_WINDOWS := $(findstring Windows_NT,$(OS))

BUILD_DIR := build
SRC_DIRS := src
LIB_DIR := libs

ifeq ($(IS_WINDOWS), Windows_NT)
	AUDIO_FLAGS := -lole32 -lxaudio2_8
	PLATFORM_LDFLAGS := -lopengl32 -lgdi32 -lXinput1_3  $(AUDIO_FLAGS)
else
	PLATFORM_LDFLAGS :=  -lGL -ldl -lrt -lX11
endif

LDFLAGS := $(LDFLAGS) -lm $(PLATFORM_LDFLAGS)

# Find all the C and C++ files we want to compile
# Note the single quotes around the * expressions. Make will incorrectly expand these otherwise.
# SRCS := $(shell find $(SRC_DIRS) -name '*.cpp' -or -name '*.c' -or -name '*.s')
SRCS := $(SRC_DIRS)/all.c

# String substitution for every C/C++ file.
# As an example, hello.cpp turns into ./build/hello.cpp.o
OBJS := $(SRCS:%=$(BUILD_DIR)/%.o)

# String substitution (suffix version without %).
# As an example, ./build/hello.cpp.o turns into ./build/hello.cpp.d
DEPS := $(OBJS:.o=.d)

# Every folder in ./src will need to be passed to GCC so that it can find header files
INC_DIRS := $(shell find $(SRC_DIRS) -type d)
# Add a prefix to INC_DIRS. So moduleA would become -ImoduleA. GCC understands this -I flag
INC_FLAGS := $(addprefix -I,$(INC_DIRS))
# TODO: Figure out how to auto detect these.
EXT_INC_FLAGS := -Iexternal/glad -Iexternal/stb

# The -MMD and -MP flags together generate Makefiles for us!
# These files will have .d instead of .o as the output.
CPPFLAGS := $(INC_FLAGS) $(EXT_INC_FLAGS) -MMD -MP -g3 -Wall -Wshadow

PLATFORM_FLAG := WIN32
BTFLAGS := -DUNITY_BUILD=1 

# Aseprite atlas -> PNG + generated SPRITE_LIST (see tools/aseprite_export.lua).
# Override on the command line if Aseprite lives elsewhere: make ASEPRITE=/path/to/aseprite
ifeq ($(IS_WINDOWS), Windows_NT)
	ASEPRITE ?= "C:/Program Files (x86)/Steam/steamapps/common/Aseprite/Aseprite.exe"
else
	ASEPRITE ?= aseprite
endif
SPRITE_SCRIPT := tools/aseprite_export.lua
SPRITE_ASE := assets/textures/all.aseprite
SPRITE_PNG := assets/textures/all.png
SPRITE_GEN := $(SRC_DIRS)/generated/sprites.gen.c
# touch keeps the PNG newer than the .c so make doesn't consider it stale on the next run.
EXPORT_SPRITES = $(ASEPRITE) -b $(SPRITE_ASE) --script-param png=$(SPRITE_PNG) --script-param c=$(SPRITE_GEN) \
	--script $(SPRITE_SCRIPT) && touch $(SPRITE_PNG)

# assets/sounds/*.wav -> generated SOUND_LIST (see tools/gen_sound_list.awk).
SOUNDS_DIR := assets/sounds
SOUND_SCRIPT := tools/gen_sound_list.awk
SOUND_GEN := $(SRC_DIRS)/generated/sounds.gen.c
SOUND_WAVS := $(sort $(wildcard $(SOUNDS_DIR)/*.wav))
# Remembers which .wav files SOUND_GEN was built from (sets SOUND_WAVS_PREV).
SOUND_PREV := $(BUILD_DIR)/sounds.mk
-include $(SOUND_PREV)

# The final build step.
$(BUILD_DIR)/$(TARGET_EXEC): $(OBJS) $(SPRITE_PNG)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

# Build step for C source
$(BUILD_DIR)/%.c.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(BTFLAGS) -D L_PLATFORM=$(PLATFORM_FLAG) -c $< -o $@ $(LDFLAGS)


raylib: PLATFORM_FLAG := RAYLIB
raylib: LDFLAGS := -lraylib -L/raylib/raylib/src -I/raylib/raylib/src  -lwinmm $(LDFLAGS)
raylib: BTFLAGS := -DPLATFORM_DESKTOP=1 -DNK_INCLUDE_DEFAULT_ALLOCATOR=1 $(BTFLAGS)
raylib: $(BUILD_DIR)/$(TARGET_EXEC)


.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)

# Exports the PNG and writes the SPRITE_LIST file in one Aseprite run. The objects depend on the generated file
# explicitly so it exists before the first compile (after that the -MMD .d files track it too).
$(SPRITE_GEN): $(SPRITE_ASE) $(SPRITE_SCRIPT)
	mkdir -p $(dir $@)
	$(EXPORT_SPRITES)

# The PNG is written by the rule above; if it goes missing on its own, force a re-export.
$(SPRITE_PNG): $(SPRITE_GEN)
	@test -f $@ || { $(EXPORT_SPRITES); }

$(OBJS): $(SPRITE_GEN)

.PHONY: sprites
sprites: $(SPRITE_GEN) $(SPRITE_PNG)

# Timestamps can't show that a .wav was removed or renamed, so compare the list of names with last time's instead.
# Make does that itself, so nothing is run when the list is unchanged. Editing a .wav's contents doesn't regenerate.
$(SOUND_GEN): $(SOUND_SCRIPT)
	@mkdir -p $(dir $@) $(BUILD_DIR)
	@LC_ALL=C awk -f $(SOUND_SCRIPT) $@ $(SOUNDS_DIR)/*.wav
	@echo 'SOUND_WAVS_PREV := $(SOUND_WAVS)' > $(SOUND_PREV)

ifneq ($(SOUND_WAVS),$(SOUND_WAVS_PREV))
$(SOUND_GEN): FORCE
endif

$(OBJS): $(SOUND_GEN)

.PHONY: sounds FORCE
sounds: $(SOUND_GEN)
FORCE:

mono:
	@for f in $(SOUNDS_DIR)/*.wav; do \
		[ -e "$$f" ] || continue; \
		tmp="$$(dirname "$$f")/.tmp_$$(basename "$$f")"; \
		echo "Converting $$f to mono..."; \
		ffmpeg -y -loglevel error -i "$$f" -ac 1 "$$tmp" && mv "$$tmp" "$$f" || { \
			echo "Failed: $$f"; rm -f "$$tmp"; \
		}; \
	done
	@echo "Done."

# Include the .d makefiles. The - at the front suppresses the errors of missing
# Makefiles. Initially, all the .d files will be missing, and we don't want those
# errors to show up.
-include $(DEPS)
