// Blaz Bracko (ScriptoxD)
// 02.01.2027

#ifndef SUGAR_RING_BUFFER_H
#define SUGAR_RING_BUFFER_H

////////////////////////////
// Internal type definitions
////////////////////////////

typedef struct SugarRingBufferContext SugarRingBufferContext;

///////////////////////////////////
// Internal API: Context management
///////////////////////////////////

SugarRingBufferContext *INTERNAL_sugar_ring_buffer_create_context();
SugarS8 INTERNAL_sugar_ring_buffer_kill_context(SugarRingBufferContext *rb_ctx);
SugarS8 INTERNAL_sugar_ring_buffer_reset_context(SugarRingBufferContext *rb_ctx);

////////////////////////
// Internal API: Getters
////////////////////////

SugarSize INTERNAL_sugar_ring_buffer_get_max_capacity(SugarRingBufferContext *rb_ctx);
SugarSize INTERNAL_sugar_ring_buffer_get_current_capacity(SugarRingBufferContext *rb_ctx);
SugarSize INTERNAL_sugar_ring_buffer_get_free_capacity(SugarRingBufferContext *rb_ctx);

////////////////////////
// Internal API: Setters
////////////////////////

SugarS8 INTERNAL_sugar_ring_buffer_set_max_capacity(SugarRingBufferContext *rb_ctx, SugarSize max_capacity_bytes);

///////////////////////////////////////
// Internal API: Ring buffer operations
///////////////////////////////////////

SugarSize INTERNAL_sugar_ring_buffer_write(SugarRingBufferContext *rb_ctx, void *audio_buffer, SugarSize audio_buffer_size_bytes);
SugarSize INTERNAL_sugar_ring_buffer_read(SugarRingBufferContext *rb_ctx, void *audio_buffer, SugarSize audio_buffer_size_bytes);

#endif /* SUGAR_RING_BUFFER_H */
