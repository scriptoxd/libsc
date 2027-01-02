// Blaz Bracko (ScriptoxD)
// 02.01.2027

////////////
// Libraries
////////////

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "sugar_types.h"
#include "sugar_ring_buffer.h"

///////////////////////////
// Private type definitions
///////////////////////////

typedef struct SugarRingBufferContext {
    void *audio__buffer;
    SugarSize bytes__max;
    SugarSize bytes__current;
    SugarSize idx__write;
    SugarSize idx__read;
} SugarRingBufferContext;

//////////////////
// Private helpers
//////////////////

static void PRIVATE_sugar_ring_buffer_zeromem_context(SugarRingBufferContext *rb_ctx) {
    if(rb_ctx->audio__buffer != NULL) {
        memset(rb_ctx->audio__buffer, 0, rb_ctx->bytes__max);
    }
    rb_ctx->bytes__max = 0;
    rb_ctx->bytes__current = 0;
    rb_ctx->idx__write = 0;
    rb_ctx->idx__read = 0;
}

static void PRIVATE_sugar_ring_buffer_resetmem_context(SugarRingBufferContext *rb_ctx) {
    rb_ctx->idx__write = 0;
    rb_ctx->idx__read = 0;
    rb_ctx->bytes__current = 0;
}

///////////////////////////////////
// Internal API: Context management
///////////////////////////////////

SugarRingBufferContext *INTERNAL_sugar_ring_buffer_create_context() {
    SugarRingBufferContext *rb_ctx = calloc(1, sizeof(*rb_ctx));
    if(rb_ctx == NULL) {
        return NULL;
    }
    rb_ctx->audio__buffer = NULL;
    return rb_ctx;
}

SugarS8 INTERNAL_sugar_ring_buffer_kill_context(SugarRingBufferContext *rb_ctx) {
    if(rb_ctx == NULL) {
        return -1;
    }
    PRIVATE_sugar_ring_buffer_zeromem_context(rb_ctx);
    free(rb_ctx->audio__buffer);
    free(rb_ctx);
    return 0;
}

SugarS8 INTERNAL_sugar_ring_buffer_reset_context(SugarRingBufferContext *rb_ctx) {
    if(rb_ctx == NULL) {
        return -1;
    }
    PRIVATE_sugar_ring_buffer_resetmem_context(rb_ctx);
    return 0;
}

////////////////////////
// Internal API: Getters
////////////////////////

SugarSize INTERNAL_sugar_ring_buffer_get_max_capacity(SugarRingBufferContext *rb_ctx) {
    if(rb_ctx == NULL) {
        return 0;
    }
    return rb_ctx->bytes__max;
}

SugarSize INTERNAL_sugar_ring_buffer_get_current_capacity(SugarRingBufferContext *rb_ctx) {
    if(rb_ctx == NULL) {
        return 0;
    }
    return rb_ctx->bytes__current;
}

SugarSize INTERNAL_sugar_ring_buffer_get_free_capacity(SugarRingBufferContext *rb_ctx) {
    if(rb_ctx == NULL) {
        return 0;
    }
    return rb_ctx->bytes__max - rb_ctx->bytes__current;
}

////////////////////////
// Internal API: Setters
////////////////////////

SugarS8 INTERNAL_sugar_ring_buffer_set_max_capacity(SugarRingBufferContext *rb_ctx, SugarSize max_capacity_bytes) {
    if(rb_ctx == NULL) {
        return -1;
    }
    if(max_capacity_bytes == 0) {
        return -1;
    }
    void *audio_buffer = calloc(max_capacity_bytes, sizeof(SugarU8));
    if(audio_buffer == NULL) {
        return -1;
    }
    if(rb_ctx->audio__buffer != NULL) {
        free(rb_ctx->audio__buffer);
    }
    rb_ctx->audio__buffer = audio_buffer;
    rb_ctx->bytes__max = max_capacity_bytes;
    PRIVATE_sugar_ring_buffer_resetmem_context(rb_ctx);
    return 0;
}

///////////////////////////////////////
// Internal API: Ring buffer operations
///////////////////////////////////////

SugarSize INTERNAL_sugar_ring_buffer_write(SugarRingBufferContext *rb_ctx, void *audio_buffer, SugarSize audio_buffer_size_bytes) {
    if(rb_ctx == NULL) {
        return 0;
    }
    if(rb_ctx->audio__buffer == NULL || rb_ctx->bytes__max == 0) {
        return 0;
    }
    if(audio_buffer == NULL || audio_buffer_size_bytes == 0) {
        return 0;
    }
    if(audio_buffer_size_bytes == 0) {
        return 0;
    }
    SugarSize free_space = rb_ctx->bytes__max - rb_ctx->bytes__current;
    SugarSize to_write = (audio_buffer_size_bytes < free_space) ? audio_buffer_size_bytes : free_space;
    if(to_write == 0) {
        return 0;
    }
    // 1. Write from idx__write up to the end of the array
    SugarSize first_chunk = rb_ctx->bytes__max - rb_ctx->idx__write;
    if(first_chunk > to_write) {
        first_chunk = to_write;
    }
    memcpy((SugarU8 *)rb_ctx->audio__buffer + rb_ctx->idx__write, audio_buffer, first_chunk);
    // 2. Wrap around: write the remainder starting at index 0
    SugarSize second_chunk = to_write - first_chunk;
    if(second_chunk > 0) {
        memcpy(rb_ctx->audio__buffer, (SugarU8 *)audio_buffer + first_chunk, second_chunk);
    }
    rb_ctx->idx__write = (rb_ctx->idx__write + to_write) % rb_ctx->bytes__max;
    rb_ctx->bytes__current += to_write;
    return to_write;
}

SugarSize INTERNAL_sugar_ring_buffer_read(SugarRingBufferContext *rb_ctx, void *audio_buffer, SugarSize audio_buffer_size_bytes) {
    if(rb_ctx == NULL) {
        return 0;
    }
    if(rb_ctx->audio__buffer == NULL || rb_ctx->bytes__max == 0) {
        return 0;
    }
    if(audio_buffer == NULL) {
        return 0;
    }
    if(audio_buffer_size_bytes == 0) {
        return 0;
    }
    SugarSize to_read = (audio_buffer_size_bytes < rb_ctx->bytes__current) ? audio_buffer_size_bytes : rb_ctx->bytes__current;
    if(to_read == 0) {
        return 0;
    }
    // 1. Read from idx__read up to the end of the array
    SugarSize first_chunk = rb_ctx->bytes__max - rb_ctx->idx__read;
    if(first_chunk > to_read) {
        first_chunk = to_read;
    }
    memcpy(audio_buffer, (SugarU8 *)rb_ctx->audio__buffer + rb_ctx->idx__read, first_chunk);
    // 2. Wrap around: read the remainder starting at index 0
    SugarSize second_chunk = to_read - first_chunk;
    if(second_chunk > 0) {
        memcpy((SugarU8 *)audio_buffer + first_chunk, rb_ctx->audio__buffer, second_chunk);
    }
    rb_ctx->idx__read = (rb_ctx->idx__read + to_read) % rb_ctx->bytes__max;
    rb_ctx->bytes__current -= to_read;
    return to_read;
}
