// Blaz Bracko (ScriptoxD)
// 02.01.2027

#ifndef SUGAR_PULSE_SIMPLE_H
#define SUGAR_PULSE_SIMPLE_H

////////////////////////////
// Internal type definitions
////////////////////////////

typedef struct SugarPulseSimpleContext SugarPulseSimpleContext;

typedef struct SugarPulseSimpleSpec {
    const SugarU32 *sample_rate;
    const SugarU8 *channels;
} SugarPulseSimpleSpec;

typedef struct SugarPulseSimplePActl {
    const SugarU8 *volume_percent;
    const SugarU32 *sink_input_index;
} SugarPulseSimplePActl;

///////////////////////////////////
// Internal API: Context management
///////////////////////////////////

SugarPulseSimpleContext *INTERNAL_sugar_pulse_simple_create_context(void);
SugarS8 INTERNAL_sugar_pulse_simple_kill_context(SugarPulseSimpleContext *pulse_ctx);
SugarS8 INTERNAL_sugar_pulse_simple_reset_context(SugarPulseSimpleContext *pulse_ctx);

////////////////////////
// Internal API: Getters
////////////////////////

const SugarSChar* INTERNAL_sugar_pulse_simple_get_client_name(SugarPulseSimpleContext *pulse_ctx);
SugarPulseSimpleSpec INTERNAL_sugar_pulse_simple_get_spec(SugarPulseSimpleContext *pulse_ctx);
SugarPulseSimplePActl INTERNAL_sugar_pulse_simple_get_pactl(SugarPulseSimpleContext *pulse_ctx);

////////////////////////
// Internal API: Setters
////////////////////////

SugarS8 INTERNAL_sugar_pulse_simple_set_client_name(SugarPulseSimpleContext *pulse_ctx, const SugarSChar *client_name);
SugarS8 INTERNAL_sugar_pulse_simple_set_spec_sample_rate(SugarPulseSimpleContext *pulse_ctx, SugarU32 sample_rate);
SugarS8 INTERNAL_sugar_pulse_simple_set_spec_channels(SugarPulseSimpleContext *pulse_ctx, SugarU8 channels);
SugarS8 INTERNAL_sugar_pulse_simple_set_pactl_volume(SugarPulseSimpleContext *pulse_ctx, SugarU8 volume_percent);

//////////////////////////////////////
// Internal API: PulseAudio operations
//////////////////////////////////////

SugarS8 INTERNAL_sugar_pulse_simple_connect(SugarPulseSimpleContext *pulse_ctx);
SugarS8 INTERNAL_sugar_pulse_simple_write_buffer(SugarPulseSimpleContext *pulse_ctx, const SugarUChar *audio_buffer, SugarSize audio_buffer_size);

#endif /* SUGAR_PULSE_SIMPLE_H */
