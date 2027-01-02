// Blaz Bracko (ScriptoxD)
// 02.01.2027

////////////
// Libraries
////////////

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <inttypes.h>
#include <pulse/simple.h>

#include "sugar_types.h"
#include "sugar_pulse_simple.h"

///////////////////////////
// Private type definitions
///////////////////////////

typedef FILE SugarFile;

typedef pa_simple SugarPulseSimple;

typedef pa_sample_spec SugarPulseSimpleSpecInternal;

typedef pa_buffer_attr SugarPulseSimpleAttr;

typedef struct SugarPulseSimpleContext {
    SugarSChar client__name[64];
    SugarU8 connection__volume__percent;
    SugarU8 spec__channels;
    SugarU32 connection__sink__input__index;
    SugarU32 spec__sample__rate;
    SugarPulseSimple* connection__handle;
} SugarPulseSimpleContext;

//////////////////
// Private helpers
//////////////////

static void PRIVATE_sugar_pulse_simple_zeromem_context(SugarPulseSimpleContext *pulse_ctx) {
    memset(pulse_ctx->client__name, 0, sizeof(pulse_ctx->client__name));
    pulse_ctx->connection__volume__percent = 0;
    pulse_ctx->spec__channels = 0;
    pulse_ctx->connection__sink__input__index = 0;
    pulse_ctx->spec__sample__rate = 0;
}

///////////////////////////////////
// Internal API: Context management
///////////////////////////////////

SugarPulseSimpleContext *INTERNAL_sugar_pulse_simple_create_context(void) {
    SugarPulseSimpleContext *pulse_ctx = calloc(1, sizeof(*pulse_ctx));
    if(!pulse_ctx) {
        return NULL;
    }
    pulse_ctx->connection__handle = NULL;
    return pulse_ctx;
}

SugarS8 INTERNAL_sugar_pulse_simple_kill_context(SugarPulseSimpleContext *pulse_ctx) {
    if(pulse_ctx == NULL) {
        return -1;
    }
    if(pulse_ctx->connection__handle != NULL) {
        pa_simple_free(pulse_ctx->connection__handle);
        pulse_ctx->connection__handle = NULL;
    }
    PRIVATE_sugar_pulse_simple_zeromem_context(pulse_ctx);
    free(pulse_ctx);
    return 0;
}

SugarS8 INTERNAL_sugar_pulse_simple_reset_context(SugarPulseSimpleContext *pulse_ctx) {
    if(pulse_ctx == NULL) {
        return -1;
    }
    if(pulse_ctx->connection__handle != NULL) {
        pa_simple_free(pulse_ctx->connection__handle);
        pulse_ctx->connection__handle = NULL;
    }
    PRIVATE_sugar_pulse_simple_zeromem_context(pulse_ctx);
    return 0;
}

////////////////////////
// Internal API: Getters
////////////////////////

const SugarSChar* INTERNAL_sugar_pulse_simple_get_client_name(SugarPulseSimpleContext *pulse_ctx) {
    if(pulse_ctx == NULL) {
        return NULL;
    }
    return pulse_ctx->client__name;
}

SugarPulseSimpleSpec INTERNAL_sugar_pulse_simple_get_spec(SugarPulseSimpleContext *pulse_ctx) {
    SugarPulseSimpleSpec spec = {0};
    if(pulse_ctx == NULL) {
        return spec;
    }
    spec.sample_rate = &pulse_ctx->spec__sample__rate;
    spec.channels = &pulse_ctx->spec__channels;
    return spec;
}

SugarPulseSimplePActl INTERNAL_sugar_pulse_simple_get_pactl(SugarPulseSimpleContext *pulse_ctx) {
    SugarPulseSimplePActl pactl = {0};
    if(pulse_ctx == NULL) {
        return pactl;
    }
    pactl.volume_percent = &pulse_ctx->connection__volume__percent;
    pactl.sink_input_index = &pulse_ctx->connection__sink__input__index;
    return pactl;
}

////////////////////////
// Internal API: Setters
////////////////////////

SugarS8 INTERNAL_sugar_pulse_simple_set_client_name(SugarPulseSimpleContext *pulse_ctx, const SugarSChar *client_name) {
    if(pulse_ctx == NULL) {
        return -1;
    }
    if(client_name == NULL) {
        return -1;
    }
    snprintf(pulse_ctx->client__name, sizeof(pulse_ctx->client__name), "%s", client_name);
    return 0;
}

SugarS8 INTERNAL_sugar_pulse_simple_set_spec_sample_rate(SugarPulseSimpleContext *pulse_ctx, SugarU32 sample_rate) {
    if(pulse_ctx == NULL) {
        return -1;
    }
    if(sample_rate <= 0 || sample_rate > PA_RATE_MAX) {
        return -1;
    }
    pulse_ctx->spec__sample__rate = sample_rate;
    return 0;
}

SugarS8 INTERNAL_sugar_pulse_simple_set_spec_channels(SugarPulseSimpleContext *pulse_ctx, SugarU8 channels) {
    if(pulse_ctx == NULL) {
        return -1;
    }
    if(channels <= 0 || channels > PA_CHANNELS_MAX) {
        return -1;
    }
    pulse_ctx->spec__channels = channels;
    return 0;
}

SugarS8 INTERNAL_sugar_pulse_simple_set_pactl_volume(SugarPulseSimpleContext *pulse_ctx, SugarU8 volume_percent) {
    if(pulse_ctx == NULL) {
        return -1;
    }
    if(volume_percent > 100) {
        volume_percent = 100;
    }
    char cmd_volume_percent[512];
    snprintf(cmd_volume_percent, sizeof(cmd_volume_percent), "pactl set-sink-input-volume %" PRId32 " %" PRIu8 "%%", pulse_ctx->connection__sink__input__index, volume_percent);
    int ret = system(cmd_volume_percent);
    if(ret != 0) {
        return -1;
    }
    pulse_ctx->connection__volume__percent = volume_percent;
    return 0;
}

//////////////////////////////////////
// Internal API: PulseAudio operations
//////////////////////////////////////

SugarS8 INTERNAL_sugar_pulse_simple_connect(SugarPulseSimpleContext *pulse_ctx) {
    if(pulse_ctx == NULL) {
        return -1;
    }
    if(pulse_ctx->connection__handle != NULL) {
        return -1;
    }
    SugarPulseSimpleSpecInternal ss;
    ss.format = PA_SAMPLE_S16LE;
    ss.rate = pulse_ctx->spec__sample__rate;
    ss.channels = pulse_ctx->spec__channels;
    if(!pa_sample_spec_valid(&ss)) {
        return -1;
    }
    SugarPulseSimpleAttr attr = {
        .maxlength = (SugarU32) -1,
        .tlength = pa_usec_to_bytes(250000, &ss),
        .prebuf = (SugarU32) -1,
        .minreq = (SugarU32) -1
    };
    SugarSi pa_error_code = 0;
    SugarPulseSimple *s = pa_simple_new(NULL, pulse_ctx->client__name, PA_STREAM_PLAYBACK, NULL, "Playback", &ss, NULL, &attr, &pa_error_code);
    if(s == NULL) {
        return -1;
    }
    SugarSChar cmd_sink_input_index[512];
    snprintf(cmd_sink_input_index, sizeof(cmd_sink_input_index), "pactl list sink-inputs | awk '/Sink Input #/{id=$3} /application.name = \"%s\"/{print id}' | tr -d '#'", pulse_ctx->client__name);
    SugarFile *fp_sink_input_index = popen(cmd_sink_input_index, "r");
    if(fp_sink_input_index == NULL) {
        pa_simple_free(s);
        return -1;
    }
    SugarU32 sink_input_index = 0;
    if(fscanf(fp_sink_input_index, "%u", &sink_input_index) != 1) {
        pclose(fp_sink_input_index);
        pa_simple_free(s);
        return -1;
    }
    pclose(fp_sink_input_index);
    SugarSChar cmd_volume_percent[512];
    snprintf(cmd_volume_percent, sizeof(cmd_volume_percent), "pactl list sink-inputs | awk -v id=\"%" PRId32 "\" '/Sink Input #/{match_id=($3 ~ id)} match_id && /Volume:/{print $5; exit}' | tr -d '%%'", sink_input_index);
    SugarFile *fp_volume_percent = popen(cmd_volume_percent, "r");
    if(fp_volume_percent == NULL) {
        pa_simple_free(s);
        return -1;
    }
    SugarU8 volume_percent = 0;
    if(fscanf(fp_volume_percent, "%hhu", &volume_percent) != 1) {
        pclose(fp_volume_percent);
        pa_simple_free(s);
        return -1;
    }
    pclose(fp_volume_percent);
    pulse_ctx->connection__sink__input__index = sink_input_index;
    pulse_ctx->connection__volume__percent = volume_percent;
    pulse_ctx->connection__handle = s;
    return 0;
}

SugarS8 INTERNAL_sugar_pulse_simple_write_buffer(SugarPulseSimpleContext *pulse_ctx, const SugarUChar *audio_buffer, SugarSize audio_buffer_size) {
    if(pulse_ctx == NULL) {
        return -1;
    }
    if(pulse_ctx->connection__handle == NULL) {
        return -1;
    }
    if(audio_buffer == NULL || audio_buffer_size == 0) {
        return -1;
    }
    SugarSi pa_error_code = 0;
    if(pa_simple_write(pulse_ctx->connection__handle, audio_buffer, audio_buffer_size, &pa_error_code) < 0) {
        return -1;
    }
    return 0;
}
