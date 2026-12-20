#include "nano_core.h"

#if defined(OS_DETECTION_ENABLE)
#    include "os_detection.h"
#endif

void toggle_drag_scroll(void);
void cycle_dpi(void);

static bool     nano_scroll_enabled    = false;
static bool     nano_motion_active     = false;
static uint32_t nano_last_motion_timer = 0;
static uint32_t nano_last_event_timer  = 0;

#define NANO_MOTION_IDLE_TIMEOUT_MS 400u
#define NANO_MOVE_EVENT_PERIOD_MS 120u

// macOS speeds scrolling up and Windows moves a fixed number of lines per
// step, so the same movement scrolls less on Windows. In scroll mode on
// Windows, trackball movement is scaled by this before the Ploopy code turns
// it into scroll steps.
#define NANO_WINDOWS_SCROLL_MULTIPLIER 1.30f

static float nano_scroll_carry_x = 0.0f;
static float nano_scroll_carry_y = 0.0f;

static bool nano_host_is_windows(void) {
#if defined(OS_DETECTION_ENABLE)
    return detected_host_os() == OS_WINDOWS;
#else
    return false;
#endif
}

// Scales one axis and keeps the fraction for the next report, so slow
// movement speeds up too.
static mouse_xy_report_t nano_scale_scroll_axis(mouse_xy_report_t value, float *carry) {
    float scaled = (float)value * NANO_WINDOWS_SCROLL_MULTIPLIER + *carry;

    if (scaled > MOUSE_REPORT_XY_MAX) {
        scaled = MOUSE_REPORT_XY_MAX;
    } else if (scaled < MOUSE_REPORT_XY_MIN) {
        scaled = MOUSE_REPORT_XY_MIN;
    }

    const mouse_xy_report_t whole = (mouse_xy_report_t)scaled;
    *carry                        = scaled - (float)whole;
    return whole;
}

static void nano_toggle_scroll(void) {
    toggle_drag_scroll();
    nano_scroll_enabled = !nano_scroll_enabled;
    nano_emit_event(NANO_EVENT_SCROLL_STATE, nano_scroll_enabled ? 1u : 0u);
}

static void nano_cycle_dpi(void) {
    cycle_dpi();
}

static void nano_bootloader(void) {
    reset_keyboard();
}

void nano_handle_command(uint8_t command_id, uint16_t arg) {
    (void)arg;

    switch (command_id) {
        case NANO_CMD_TOGGLE_SCROLL:
            nano_toggle_scroll();
            break;
        case NANO_CMD_BOOTLOADER:
            nano_bootloader();
            break;
        case NANO_CMD_CYCLE_DPI:
            nano_cycle_dpi();
            break;
        default:
            break;
    }
}

void nano_emit_event(uint8_t event_id, uint16_t arg) {
#if defined(RAW_ENABLE)
    if (nano_accept_raw_commands()) {
        nano_transport_raw_send_event(event_id, arg);
    }
#else
    (void)event_id;
    (void)arg;
#endif
}

void nano_core_post_init(void) {
    nano_last_motion_timer = timer_read32();
    nano_last_event_timer  = nano_last_motion_timer;
}

report_mouse_t nano_core_pointing_device_task(report_mouse_t mouse_report) {
    uint32_t now   = timer_read32();
    bool     moved = mouse_report.x != 0 || mouse_report.y != 0 || mouse_report.h != 0 || mouse_report.v != 0;

    if (moved) {
        nano_last_motion_timer = now;

        if (!nano_motion_active) {
            nano_motion_active = true;
            nano_emit_event(NANO_EVENT_MOVE_START, 0u);
            nano_last_event_timer = now;
        } else if (timer_elapsed32(nano_last_event_timer) >= NANO_MOVE_EVENT_PERIOD_MS) {
            nano_emit_event(NANO_EVENT_MOVE_START, 0u);
            nano_last_event_timer = now;
        }

        nano_transport_emit_led_beacon();
    } else if (nano_motion_active && timer_elapsed32(nano_last_motion_timer) >= NANO_MOTION_IDLE_TIMEOUT_MS) {
        nano_motion_active = false;
        nano_emit_event(NANO_EVENT_MOVE_STOP, 0u);
    }

    if (nano_scroll_enabled && nano_host_is_windows()) {
        mouse_report.x = nano_scale_scroll_axis(mouse_report.x, &nano_scroll_carry_x);
        mouse_report.y = nano_scale_scroll_axis(mouse_report.y, &nano_scroll_carry_y);
    }

    return mouse_report;
}

void nano_core_housekeeping_task(void) {
    nano_transport_led_housekeeping();
}
