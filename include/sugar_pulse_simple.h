// Blaz Bracko (ScriptoxD)
// 22.12.2026

#ifndef SUGAR_PULSE_SIMPLE_H
#define SUGAR_PULSE_SIMPLE_H

//////////////////////////
// Public type definitions
//////////////////////////

typedef struct SugarPulseSimpleContext SugarPulseSimpleContext;

typedef struct SugarPulseSimpleSpec {
    const SugarU32 *sample_rate;
    const SugarU8 *channels;
} SugarPulseSimpleSpec;

typedef struct SugarPulseSimplePActl {
    const SugarU8 *volume_percent;
    const SugarU32 *sink_input_index;
} SugarPulseSimplePActl;

//////////////////////////
// API: Context management
//////////////////////////

SugarPulseSimpleContext *sugar_pulse_simple_create_context();
SugarS8 sugar_pulse_simple_kill_context(SugarPulseSimpleContext *pulse_ctx);
SugarS8 sugar_pulse_simple_reset_context(SugarPulseSimpleContext *pulse_ctx);

///////////////
// API: Getters
///////////////

const char* sugar_pulse_simple_get_client_name(SugarPulseSimpleContext *pulse_ctx);
SugarPulseSimpleSpec sugar_pulse_simple_get_spec(SugarPulseSimpleContext *pulse_ctx);
SugarPulseSimplePActl sugar_pulse_simple_get_pactl(SugarPulseSimpleContext *pulse_ctx);

///////////////
// API: Setters
///////////////

SugarS8 sugar_pulse_simple_set_client_name(SugarPulseSimpleContext *pulse_ctx, const SugarChar *client_name);
SugarS8 sugar_pulse_simple_set_spec_sample_rate(SugarPulseSimpleContext *pulse_ctx, SugarU32 sample_rate);
SugarS8 sugar_pulse_simple_set_spec_channels(SugarPulseSimpleContext *pulse_ctx, SugarU8 channels);
SugarS8 sugar_pulse_simple_set_pactl_volume(SugarPulseSimpleContext *pulse_ctx, SugarU8 volume_percent);

//////////////////
// API: Operations
//////////////////

SugarS8 sugar_pulse_simple_connect(SugarPulseSimpleContext *pulse_ctx);
SugarS8 sugar_pulse_simple_write_buffer(SugarPulseSimpleContext *pulse_ctx, const SugarChar *buffer, SugarSize buffer_size);

/////////
// UNUSED
/////////

// void sugar_pulse_simple_apply_volume_gain_s16(SugarPulseSimpleContext *pulse_ctx, void *buffer, SugarSize buffer_size);

#endif /* SUGAR_PULSE_SIMPLE_H */
