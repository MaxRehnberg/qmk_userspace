ENCODER_MAP_ENABLE = yes
REPEAT_KEY_ENABLE = yes
CAPS_WORD_ENABLE = yes
COMBO_ENABLE = yes
LAYER_LOCK_ENABLE = yes
MOUSE_KEY_ENABLE = yes
RGB_MATRIX_ENABLE = yes
RGB_MATRIX_DRIVER = ws2812
LEADER_ENABLE = yes
RAW_ENABLE = yes
# App switcher: Cmd+Tab on macOS, Alt+Tab on Windows
OS_DETECTION_ENABLE = yes


# Add custom source files
SRC += rgb_config.c
SRC += app_switcher.c
SRC += arcane.c
SRC += leader_config.c
SRC += ploopy.c
SRC += split_sync.c
SRC += swedish_typing.c
SRC += tap_hold.c

# This adds module functionality to your keyboard (files found in users/halcyon_modules)
USER_NAME := halcyon_modules
