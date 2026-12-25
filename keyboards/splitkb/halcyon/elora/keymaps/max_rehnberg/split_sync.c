// Keeps the two halves in step. The half with the cable knows what is typed and
// which settings are chosen; the other half needs some of that for its lighting.
// QMK already sends the layers.
#include QMK_KEYBOARD_H
#include <string.h>
#include "leader.h"
#include "rgb_config.h"
#include "sentence_case.h"
#include "split_sync.h"
#include "split_util.h"
#include "transactions.h"

static typing_status_t typing_status;
static bool            lighting_save_pending = false;

typing_status_t split_sync_typing_status(void) {
    return typing_status;
}

static void receive_typing_status(uint8_t in_size, const void *in_data, uint8_t out_size, void *out_data) {
    if (in_size == sizeof(typing_status)) {
        memcpy(&typing_status, in_data, sizeof(typing_status));
    }
}

static void receive_lighting(uint8_t in_size, const void *in_data, uint8_t out_size, void *out_data) {
    uint16_t packed;
    if (in_size == sizeof(packed)) {
        memcpy(&packed, in_data, sizeof(packed));
        lighting_set_packed(packed);
        lighting_save_pending = true; // Saved from the main loop, not here.
    }
}

// Sends a value when it differs from the last one that arrived.
static void send_if_changed(int8_t id, const void *value, void *last_sent, uint8_t size) {
    if (memcmp(value, last_sent, size) != 0 && is_transport_connected() && transaction_rpc_send(id, size, value)) {
        memcpy(last_sent, value, size);
    }
}

void split_sync_init(void) {
    transaction_register_rpc(TYPING_STATUS_SYNC, receive_typing_status);
    transaction_register_rpc(LIGHTING_SYNC, receive_lighting);
}

void split_sync_task(void) {
    if (is_keyboard_master()) {
        // Neither starting value is ever a real one, so both are sent at startup.
        static typing_status_t last_typing_status = {.raw = 0xFF};
        static uint16_t        last_lighting      = 0;
        const uint16_t         lighting           = lighting_packed();

        typing_status = (typing_status_t){
            .caps_word            = is_caps_word_on(),
            .sentence_case        = is_sentence_case_on(),
            .sentence_case_primed = is_sentence_case_primed(),
            .leader               = leader_sequence_active(),
        };

        send_if_changed(TYPING_STATUS_SYNC, &typing_status, &last_typing_status, sizeof(typing_status));
        send_if_changed(LIGHTING_SYNC, &lighting, &last_lighting, sizeof(lighting));
    } else if (lighting_save_pending) {
        // Keep the same lighting settings on both halves, whichever has the cable.
        lighting_save_pending = false;
        eeconfig_update_user(lighting_packed());
    }
}
