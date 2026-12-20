// App switcher for macOS (Cmd+Tab) and Windows (Alt+Tab)
#include QMK_KEYBOARD_H
#include "timer.h"
#include "app_switcher.h"
#include "os_detection.h"

bool            app_switcher_active              = false;
static bool     app_switcher_windows             = false; // Chosen when the switcher opens.
static bool     app_switcher_alt_release_pending = false;
static uint16_t app_switcher_timer               = 0;
static uint16_t app_switcher_activation_timer    = 0;
static uint16_t app_switcher_timeout             = APP_SWITCHER_INITIAL_TIMEOUT;
static uint16_t app_switcher_alt_timer           = 0;
static bool     app_switcher_paused              = false;

// The modifier held while the switcher is open: Cmd on macOS, Alt on Windows.
static uint8_t app_switcher_modifier(void) {
    return app_switcher_windows ? KC_LALT : KC_LGUI;
}

// Function to start the app switcher
void start_app_switcher(void) {
    if (app_switcher_alt_release_pending) {
        unregister_code(KC_LALT);
        app_switcher_alt_release_pending = false;
    }

    uint16_t now = timer_read();

    app_switcher_windows = detected_host_os() == OS_WINDOWS;
    register_code(app_switcher_modifier());
    tap_code(KC_TAB);
    app_switcher_active           = true;
    app_switcher_paused           = false;
    app_switcher_timer            = now;
    app_switcher_activation_timer = now;
    app_switcher_timeout          = APP_SWITCHER_INITIAL_TIMEOUT;
}

void end_app_switcher_with_selection(void) {
    if (!app_switcher_active) {
        return;
    }
    app_switcher_active = false;
    app_switcher_paused = false;

    if (app_switcher_windows) {
        // Releasing Alt picks the highlighted window.
        unregister_code(KC_LALT);
        return;
    }

    // macOS restores a minimized window when Option is down as Cmd releases.
    register_code(KC_LALT);
    unregister_code(KC_LGUI);
    app_switcher_alt_release_pending = true;
    app_switcher_alt_timer           = timer_read();
}

// Quits the highlighted app on macOS (Cmd+Q), or closes the highlighted
// window on Windows (Delete in Alt+Tab).
void app_switcher_quit_selected(void) {
    tap_code(app_switcher_windows ? KC_DEL : KC_Q);
}

void app_switcher_task(void) {
    if (app_switcher_alt_release_pending && timer_elapsed(app_switcher_alt_timer) >= APP_SWITCHER_SELECTION_HOLD) {
        unregister_code(KC_LALT);
        app_switcher_alt_release_pending = false;
    }
}

// Function to navigate within app switcher and reset timer. The arrow keys
// move the selection in both the macOS and the Windows switcher.
void navigate_app_switcher(uint16_t direction_key) {
    tap_code(direction_key);
    app_switcher_timer = timer_read(); // Reset timer
    if (timer_elapsed(app_switcher_activation_timer) > APP_SWITCHER_ACTIVATION_GRACE_PERIOD) {
        app_switcher_timeout = APP_SWITCHER_NAVIGATION_TIMEOUT;
    }
}

// Stops the timeout while the switcher is open. Toggling again restarts it
// with the navigation timeout.
void toggle_app_switcher_pause(void) {
    app_switcher_paused = !app_switcher_paused;
    if (!app_switcher_paused) {
        app_switcher_timer   = timer_read();
        app_switcher_timeout = APP_SWITCHER_NAVIGATION_TIMEOUT;
    }
}

bool app_switcher_timed_out(void) {
    return app_switcher_active && !app_switcher_paused && timer_elapsed(app_switcher_timer) > app_switcher_timeout;
}

void app_switch(uint16_t direction_key) {
    if (!app_switcher_active) {
        start_app_switcher();
    } else {
        navigate_app_switcher(direction_key);
    }
}
