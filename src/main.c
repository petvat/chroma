#include "config/config.h"
#include "platform/platform.h"
#include "utils/logger/logger.h"
#include <stdbool.h>
#include <stdio.h>

int main(void) {
    set_log_level(LOG_LVL);

    Platform p = platform_create(c_AUDIO_RING_BUFFER_SIZE, c_SAMPLE_RATE);

    bool ui_success = p.ui.init(p.ui.ctx, c_VW, c_VH, "Chroma");
    bool audio_success =
        p.audio.init(p.audio.ctx, c_SAMPLE_RATE, c_BACKEND_AUDIO_BUFFER_SIZE);

    if (!ui_success) {
        log_msg(LOG_ERROR, "UI Init failed.");
        platform_destroy(&p);
        return 0;
    }

    if (!audio_success) {
        log_msg(LOG_ERROR, "AUDIO Init failed.");
        platform_destroy(&p);
        return 0;
    }

    platform_run(&p);

    platform_destroy(&p);
    return 0;
}
