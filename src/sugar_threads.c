// Blaz Bracko (ScriptoxD)
// 02.01.2027

////////////
// Libraries
////////////

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>

#include "sugar_types.h"
#include "sugar_cdio.h"
#include "sugar_curses.h"
#include "sugar_pulse_simple.h"
#include "sugar_utils.h"
#include "sugar_threads.h"

///////////////////////////
// Private type definitions
///////////////////////////

typedef pthread_mutex_t SugarThreadMutex;

typedef struct SugarThreadContext {
    SugarU8 error;
    SugarU8 running;
    SugarU8 paused;
    SugarU8 restart;
    SugarU8 seek;
    SugarU8 seek_direction;
    SugarU8 active_track;
    SugarThreadMutex mutex;
    SugarU8 cdio_eject;
    SugarCDIOContext *cdio_ctx;
    SugarCDIOText cdio_cdtext;
    SugarCDIOTracks cdio_tracks;
    SugarCDIOSectors cdio_sectors;
    SugarCDIOTimes cdio_times;
    SugarPulseSimpleContext *pulse_ctx;
    SugarPulseSimpleSpec pulse_spec;
    SugarPulseSimplePActl pulse_pactl;
    //SugarRingBufferContext *rb_ctx;
} SugarThreadContext;

//////////////////
// Private helpers
//////////////////

static void PRIVATE_sugar_threads_zeromem_context(SugarThreadContext *thread_ctx) {
    if(thread_ctx == NULL) {
        return;
    }
    thread_ctx->error = 0;
    thread_ctx->running = 0;
    thread_ctx->paused = 0;
    thread_ctx->restart = 0;
    thread_ctx->seek = 0;
    thread_ctx->seek_direction = 0;
    thread_ctx->active_track = 0;
    thread_ctx->cdio_eject = 0;
    memset(&thread_ctx->cdio_cdtext, 0, sizeof(SugarCDIOText));
    memset(&thread_ctx->cdio_tracks, 0, sizeof(SugarCDIOTracks));
    memset(&thread_ctx->cdio_sectors, 0, sizeof(SugarCDIOSectors));
    memset(&thread_ctx->cdio_times, 0, sizeof(SugarCDIOTimes));
    memset(&thread_ctx->pulse_spec, 0, sizeof(SugarPulseSimpleSpec));
    memset(&thread_ctx->pulse_pactl, 0, sizeof(SugarPulseSimplePActl));
}

///////////////////////////////////
// Internal API: Context management
///////////////////////////////////

SugarThreadContext *INTERNAL_sugar_threads_create_context(void) {
    SugarThreadContext *thread_ctx = calloc(1, sizeof(SugarThreadContext));
    if(thread_ctx == NULL) {
        return NULL;
    }
    thread_ctx->cdio_ctx = NULL;
    thread_ctx->pulse_ctx = NULL;
    pthread_mutex_init(&thread_ctx->mutex, NULL);
    return thread_ctx;
}

void* INTERNAL_sugar_threads_kill_context(void* arg) {
    SugarThreadContext *thread_ctx = (SugarThreadContext*)arg;
    if(thread_ctx == NULL) {
        return NULL;
    }
    pthread_mutex_lock(&thread_ctx->mutex);
    if(thread_ctx->cdio_ctx != NULL) {
        INTERNAL_sugar_cdio_kill_context(thread_ctx->cdio_ctx, thread_ctx->cdio_eject);
        thread_ctx->cdio_ctx = NULL;
    }
    if(thread_ctx->pulse_ctx != NULL) {
        INTERNAL_sugar_pulse_simple_kill_context(thread_ctx->pulse_ctx);
        thread_ctx->pulse_ctx = NULL;
    }
    PRIVATE_sugar_threads_zeromem_context(thread_ctx);
    pthread_mutex_unlock(&thread_ctx->mutex);
    pthread_mutex_destroy(&thread_ctx->mutex);
    free(thread_ctx);
    return NULL;
}

////////////////////////
// Internal API: Getters
////////////////////////

SugarU8* INTERNAL_sugar_threads_get_error(SugarThreadContext *thread_ctx) {
    if(thread_ctx == NULL) {
        return NULL;
    }
    return &thread_ctx->error;
}

////////////////////////
// Internal API: Setters
////////////////////////

SugarS8 INTERNAL_sugar_threads_set_running(SugarThreadContext *thread_ctx, SugarU8 running) {
    if(thread_ctx == NULL) {
        return -1;
    }
    if(running != 0 && running != 1) {
        return -1;
    }
    thread_ctx->running = running;
    return 0;
}

//////////////////////////////////
// Internal API: Thread operations
//////////////////////////////////

/// SUGARCUBECDIO START ///

void* INTERNAL_sugar_threads_populate_context_SCCDIO(void* arg) {
    SugarThreadContext *thread_ctx = (SugarThreadContext*)arg;
    SugarU8 error = 0;
    SugarU8 running = 1;
    pthread_mutex_lock(&thread_ctx->mutex);
    thread_ctx->error = error;
    thread_ctx->running = running;
    pthread_mutex_unlock(&thread_ctx->mutex);
    INTERNAL_sugar_cdio_silence();
    SugarCDIOContext *cdio_ctx = INTERNAL_sugar_cdio_create_context();
    if(cdio_ctx == NULL) {
        error = 1;
        running = 0;
        pthread_mutex_lock(&thread_ctx->mutex);
        thread_ctx->error = error;
        thread_ctx->running = running;
        pthread_mutex_unlock(&thread_ctx->mutex);
        sleep(2);
    }
    if(INTERNAL_sugar_cdio_set_device_path(cdio_ctx, "/dev/cdrom") == -1) {
        error = 1;
        running = 0;
        pthread_mutex_lock(&thread_ctx->mutex);
        thread_ctx->error = error;
        thread_ctx->running = running;
        pthread_mutex_unlock(&thread_ctx->mutex);
        INTERNAL_sugar_cdio_kill_context(cdio_ctx, 0);
        sleep(2);
    }
    if(INTERNAL_sugar_cdio_open_device(cdio_ctx) == -1) {
        error = 1;
        running = 0;
        pthread_mutex_lock(&thread_ctx->mutex);
        thread_ctx->error = error;
        thread_ctx->running = running;
        pthread_mutex_unlock(&thread_ctx->mutex);
        INTERNAL_sugar_cdio_kill_context(cdio_ctx, 0);
        sleep(2);
    }
    if(INTERNAL_sugar_cdio_set_selected_track(cdio_ctx, 1) == -1) {
        error = 1;
        running = 0;
        pthread_mutex_lock(&thread_ctx->mutex);
        thread_ctx->error = error;
        thread_ctx->running = running;
        pthread_mutex_unlock(&thread_ctx->mutex);
        INTERNAL_sugar_cdio_kill_context(cdio_ctx, 0);
        sleep(2);
    }
    SugarCDIOText cdio_cdtext = INTERNAL_sugar_cdio_get_cd_text(cdio_ctx);
    SugarCDIOTracks cdio_tracks = INTERNAL_sugar_cdio_get_tracks(cdio_ctx);
    if(cdio_tracks.total == NULL || cdio_tracks.active == NULL) {
        error = 1;
        running = 0;
        pthread_mutex_lock(&thread_ctx->mutex);
        thread_ctx->error = error;
        thread_ctx->running = running;
        pthread_mutex_unlock(&thread_ctx->mutex);
        INTERNAL_sugar_cdio_kill_context(cdio_ctx, 0);
        sleep(2);
    }
    SugarCDIOSectors cdio_sectors = INTERNAL_sugar_cdio_get_sectors(cdio_ctx);
    if(cdio_sectors.cd_total == NULL || cdio_sectors.cd_current == NULL) {
        error = 1;
        running = 0;
        pthread_mutex_lock(&thread_ctx->mutex);
        thread_ctx->error = error;
        thread_ctx->running = running;
        pthread_mutex_unlock(&thread_ctx->mutex);
        INTERNAL_sugar_cdio_kill_context(cdio_ctx, 0);
        sleep(2);
    }
    SugarCDIOTimes cdio_times = INTERNAL_sugar_cdio_get_times(cdio_ctx);
    if(cdio_times.cd_total == NULL || cdio_times.cd_current == NULL) {
        error = 1;
        running = 0;
        pthread_mutex_lock(&thread_ctx->mutex);
        thread_ctx->error = error;
        thread_ctx->running = running;
        pthread_mutex_unlock(&thread_ctx->mutex);
        INTERNAL_sugar_cdio_kill_context(cdio_ctx, 0);
        sleep(2);
    }
    setenv("PULSE_PROP_application.icon_name", "sugarcube", 1);
    SugarPulseSimpleContext *pulse_ctx = INTERNAL_sugar_pulse_simple_create_context();
    if(pulse_ctx == NULL) {
        error = 1;
        running = 0;
        pthread_mutex_lock(&thread_ctx->mutex);
        thread_ctx->error = error;
        thread_ctx->running = running;
        pthread_mutex_unlock(&thread_ctx->mutex);
        INTERNAL_sugar_cdio_kill_context(cdio_ctx, 0);
        sleep(2);
    }
    if(INTERNAL_sugar_pulse_simple_set_client_name(pulse_ctx, "SugarCubeCDIO") == -1) {
        error = 1;
        running = 0;
        pthread_mutex_lock(&thread_ctx->mutex);
        thread_ctx->error = error;
        thread_ctx->running = running;
        pthread_mutex_unlock(&thread_ctx->mutex);
        INTERNAL_sugar_cdio_kill_context(cdio_ctx, 0);
        INTERNAL_sugar_pulse_simple_kill_context(pulse_ctx);
        sleep(2);
    }
    if(INTERNAL_sugar_pulse_simple_set_spec_sample_rate(pulse_ctx, 44100) == -1) {
        error = 1;
        running = 0;
        pthread_mutex_lock(&thread_ctx->mutex);
        thread_ctx->error = error;
        thread_ctx->running = running;
        pthread_mutex_unlock(&thread_ctx->mutex);
        INTERNAL_sugar_cdio_kill_context(cdio_ctx, 0);
        INTERNAL_sugar_pulse_simple_kill_context(pulse_ctx);
        sleep(2);
    }
    if(INTERNAL_sugar_pulse_simple_set_spec_channels(pulse_ctx, 2) == -1) {
        error = 1;
        running = 0;
        pthread_mutex_lock(&thread_ctx->mutex);
        thread_ctx->error = error;
        thread_ctx->running = running;
        pthread_mutex_unlock(&thread_ctx->mutex);
        INTERNAL_sugar_cdio_kill_context(cdio_ctx, 0);
        INTERNAL_sugar_pulse_simple_kill_context(pulse_ctx);
        sleep(2);
    }
    SugarPulseSimpleSpec pulse_spec = INTERNAL_sugar_pulse_simple_get_spec(pulse_ctx);
    if(pulse_spec.sample_rate == NULL || pulse_spec.channels == NULL) {
        error = 1;
        running = 0;
        pthread_mutex_lock(&thread_ctx->mutex);
        thread_ctx->error = error;
        thread_ctx->running = running;
        pthread_mutex_unlock(&thread_ctx->mutex);
        INTERNAL_sugar_cdio_kill_context(cdio_ctx, 0);
        INTERNAL_sugar_pulse_simple_kill_context(pulse_ctx);
        sleep(2);
    }
    if(INTERNAL_sugar_pulse_simple_connect(pulse_ctx) == -1) {
        error = 1;
        running = 0;
        pthread_mutex_lock(&thread_ctx->mutex);
        thread_ctx->error = error;
        thread_ctx->running = running;
        pthread_mutex_unlock(&thread_ctx->mutex);
        INTERNAL_sugar_cdio_kill_context(cdio_ctx, 0);
        INTERNAL_sugar_pulse_simple_kill_context(pulse_ctx);
        sleep(2);
    }
    SugarPulseSimplePActl pulse_pactl = INTERNAL_sugar_pulse_simple_get_pactl(pulse_ctx);
    if(pulse_pactl.volume_percent == NULL || pulse_pactl.sink_input_index == NULL) {
        error = 1;
        running = 0;
        pthread_mutex_lock(&thread_ctx->mutex);
        thread_ctx->error = error;
        thread_ctx->running = running;
        pthread_mutex_unlock(&thread_ctx->mutex);
        INTERNAL_sugar_cdio_kill_context(cdio_ctx, 0);
        INTERNAL_sugar_pulse_simple_kill_context(pulse_ctx);
        sleep(2);
    }
    /*SugarSize capacity_bytes = sugar_cdio_sectors_to_bytes(sugar_cdio_ms_to_sectors(3000));
    SugarRingBufferIntContext *rb_ctx = sugar_ring_buffer_int_create_context();
    if(rb_ctx == NULL) {
        error = 1;
        running = 0;
        pthread_mutex_lock(&thread_ctx->mutex);
        thread_ctx->error = error;
        thread_ctx->running = running;
        pthread_mutex_unlock(&thread_ctx->mutex);
        sugar_cdio_kill_context(cdio_ctx, 0);
        sugar_pulse_simple_kill_context(pulse_ctx);
        sleep(2);
        return NULL;
    }
    if(sugar_ring_buffer_int_set_max_capacity(rb_ctx, capacity_bytes) == -1) {
        error = 1;
        running = 0;
        pthread_mutex_lock(&thread_ctx->mutex);
        thread_ctx->error = error;
        thread_ctx->running = running;
        pthread_mutex_unlock(&thread_ctx->mutex);
        sugar_cdio_kill_context(cdio_ctx, 0);
        sugar_pulse_simple_kill_context(pulse_ctx);
        sleep(2);
        return NULL;
    }*/
    running = 0;
    pthread_mutex_lock(&thread_ctx->mutex);
    thread_ctx->running = running;
    thread_ctx->paused = 1;
    thread_ctx->restart = 0;
    thread_ctx->seek = 0;
    thread_ctx->seek_direction = 0;
    thread_ctx->active_track = *cdio_tracks.active;
    thread_ctx->cdio_eject = 0;
    thread_ctx->cdio_ctx = cdio_ctx;
    thread_ctx->cdio_cdtext = cdio_cdtext;
    thread_ctx->cdio_tracks = cdio_tracks;
    thread_ctx->cdio_sectors = cdio_sectors;
    thread_ctx->cdio_times = cdio_times;
    thread_ctx->pulse_ctx = pulse_ctx;
    thread_ctx->pulse_spec = pulse_spec;
    thread_ctx->pulse_pactl = pulse_pactl;
    // thread_ctx->rb_ctx = rb_ctx;
    pthread_mutex_unlock(&thread_ctx->mutex);
    sleep(2);
    return NULL;
}

void* INTERNAL_sugar_threads_curses_loading_exiting_loop_SCCDIO(void* arg) {
    SugarThreadContext *thread_ctx = (SugarThreadContext*)arg;
    SugarU8 error = 0;
    SugarU8 running = 1;
    while(1) {
        pthread_mutex_lock(&thread_ctx->mutex);
        error = thread_ctx->error;
        running = thread_ctx->running;
        pthread_mutex_unlock(&thread_ctx->mutex);
        if(error == 1 || running == 0) {
            break;
        }
        SugarCursesWindowSize window_size = INTERNAL_sugar_curses_get_window_size();
        INTERNAL_sugar_curses_clear();
        INTERNAL_sugar_curses_draw_logo_SCCDIO(window_size.width, window_size.height, 0);
        INTERNAL_sugar_curses_refresh();
        usleep(16700);
    }
    return NULL;
}

void* INTERNAL_sugar_threads_curses_main_loop_SCCDIO(void* arg) {
    SugarThreadContext *thread_ctx = (SugarThreadContext*)arg;
    SugarU8 running = 0;
    SugarU8 paused = 0;
    SugarU8 restart = 0;
    SugarU8 seek = 0;
    SugarU8 seek_direction = 0;
    SugarU8 active_track = 0;
    SugarSi scrolling_text_offset = 0;
    SugarU64 previous_system_time_ms = INTERNAL_sugar_utils_get_local_ms_since_midnight();
    SugarU64 current_system_time_ms = 0;
    SugarSize longest_track_cdtext_length = 0;
    pthread_mutex_lock(&thread_ctx->mutex);
    SugarPulseSimpleContext *pulse_ctx = thread_ctx->pulse_ctx;
    const SugarSChar *cdio_device_path = INTERNAL_sugar_cdio_get_device_path(thread_ctx->cdio_ctx);
    SugarSize cdio_device_path_length = strlen(cdio_device_path);
    const SugarU16 *cdio_device_speed = INTERNAL_sugar_cdio_get_device_speed(thread_ctx->cdio_ctx);
    const SugarCDIOText cdio_cdtext = thread_ctx->cdio_cdtext;
    const SugarCDIOTracks cdio_tracks = thread_ctx->cdio_tracks;
    const SugarCDIOSectors cdio_sectors = thread_ctx->cdio_sectors;
    const SugarCDIOTimes cdio_times = thread_ctx->cdio_times;
    const SugarPulseSimplePActl pulse_pactl = thread_ctx->pulse_pactl;
    pthread_mutex_unlock(&thread_ctx->mutex);
    for(SugarU8 i = 0; i < *cdio_tracks.total; i++) {
        SugarSize track_cdtext_length = strlen(cdio_cdtext.tracks_titles[i]) + strlen(cdio_cdtext.tracks_artists[i]);
        if(track_cdtext_length > longest_track_cdtext_length) {
            longest_track_cdtext_length = track_cdtext_length;
        }
    }
    SugarU8 information_page = 0;
    SugarU8 selected_track = 1;
    SugarU8 selected_page = 1;
    SugarU8 total_pages = (*cdio_tracks.total / 10) + 1;
    SugarU8 tracks_to_list_on_current_page = 0;
    SugarU8 list_track_offset = 0;
    while(1) {
        pthread_mutex_lock(&thread_ctx->mutex);
        running = thread_ctx->running;
        paused = thread_ctx->paused;
        restart = thread_ctx->restart;
        seek = thread_ctx->seek;
        seek_direction = thread_ctx->seek_direction;
        active_track = thread_ctx->active_track;
        pthread_mutex_unlock(&thread_ctx->mutex);
        if(running == 0) {
            break;
        }
        SugarS8 input = INTERNAL_sugar_curses_poll_input();
        switch(input) {
            case SUGAR_CURSES_INPUT__KEY_0:
                pthread_mutex_lock(&thread_ctx->mutex);
                INTERNAL_sugar_pulse_simple_set_pactl_volume(pulse_ctx, *pulse_pactl.volume_percent + 5);
                pthread_mutex_unlock(&thread_ctx->mutex);
                break;
            case SUGAR_CURSES_INPUT__KEY_1:
                if(information_page == 0) {
                    selected_page--;
                    if(selected_page < 1) {
                        selected_page = total_pages;
                    }
                }
                break;
            case SUGAR_CURSES_INPUT__KEY_2:
                if(information_page == 0) {
                    selected_page++;
                    if(selected_page > total_pages) {
                        selected_page = 1;
                    }
                }
                break;
            case SUGAR_CURSES_INPUT__KEY_9:
                pthread_mutex_lock(&thread_ctx->mutex);
                INTERNAL_sugar_pulse_simple_set_pactl_volume(pulse_ctx, *pulse_pactl.volume_percent > 5 ? *pulse_pactl.volume_percent - 5 : 0);
                pthread_mutex_unlock(&thread_ctx->mutex);
                break;
            case SUGAR_CURSES_INPUT__KEY_Q:
                running = 0;
                pthread_mutex_lock(&thread_ctx->mutex);
                thread_ctx->running = running;
                pthread_mutex_unlock(&thread_ctx->mutex);
                break;
            case SUGAR_CURSES_INPUT__KEY_E:
                running = 0;
                pthread_mutex_lock(&thread_ctx->mutex);
                thread_ctx->cdio_eject = 1;
                thread_ctx->running = running;
                pthread_mutex_unlock(&thread_ctx->mutex);
                break;
            case SUGAR_CURSES_INPUT__KEY_R:
                restart = 1;
                pthread_mutex_lock(&thread_ctx->mutex);
                thread_ctx->restart = restart;
                pthread_mutex_unlock(&thread_ctx->mutex);
                break;
            case SUGAR_CURSES_INPUT__KEY_I:
                information_page = !information_page;
                break;
            case SUGAR_CURSES_INPUT__KEY_P:
            case SUGAR_CURSES_INPUT__KEY_SPACE:
                paused = !paused;
                pthread_mutex_lock(&thread_ctx->mutex);
                thread_ctx->paused = paused;
                pthread_mutex_unlock(&thread_ctx->mutex);
                break;
            case SUGAR_CURSES_INPUT__KEY_ENTER:
                pthread_mutex_lock(&thread_ctx->mutex);
                thread_ctx->active_track = selected_track;
                pthread_mutex_unlock(&thread_ctx->mutex);
                break;
            case SUGAR_CURSES_INPUT__KEY_UP:
                if(information_page == 0) {
                    selected_track--;
                    if(selected_track < 1) {
                        selected_track = *cdio_tracks.total;
                    }
                }
                break;
            case SUGAR_CURSES_INPUT__KEY_DOWN:
                if(information_page == 0) {
                    selected_track++;
                    if(selected_track > *cdio_tracks.total) {
                        selected_track = 1;
                    }
                }
                break;
            case SUGAR_CURSES_INPUT__KEY_LEFT:
                seek = 1;
                seek_direction = 0;
                pthread_mutex_lock(&thread_ctx->mutex);
                thread_ctx->seek = seek;
                thread_ctx->seek_direction = seek_direction;
                pthread_mutex_unlock(&thread_ctx->mutex);
                break;
            case SUGAR_CURSES_INPUT__KEY_RIGHT:
                seek = 1;
                seek_direction = 1;
                pthread_mutex_lock(&thread_ctx->mutex);
                thread_ctx->seek = seek;
                thread_ctx->seek_direction = seek_direction;
                pthread_mutex_unlock(&thread_ctx->mutex);
                break;
            case -1:
                break;
        }
        current_system_time_ms = INTERNAL_sugar_utils_get_local_ms_since_midnight();
        if(current_system_time_ms - previous_system_time_ms >= 150) {
            scrolling_text_offset++;
            previous_system_time_ms = current_system_time_ms;
        }
        tracks_to_list_on_current_page = 0;
        for(SugarU8 i = 1; i <= *cdio_tracks.total; i++) {
            if(i > (selected_page - 1) * 10 && i <= selected_page * 10) {
                tracks_to_list_on_current_page++;
            }
        }
        list_track_offset = (selected_page - 1) * 10;
        SugarCursesWindowSize window_size = INTERNAL_sugar_curses_get_window_size();
        SugarSChar scrolling_text_whole[4096];
        snprintf(scrolling_text_whole, sizeof(scrolling_text_whole), "%s %s by %s %s", SUGAR_SCROLLING_TEXT_CDIO__LEFT, cdio_cdtext.tracks_titles[*cdio_tracks.active - 1], cdio_cdtext.tracks_artists[*cdio_tracks.active - 1], SUGAR_SCROLLING_TEXT_CDIO__RIGHT);
        SugarSi scrolling_text_length = (SugarSi)strlen(scrolling_text_whole);
        SugarSi scrolling_text_display_length = window_size.width - 2;
        SugarSChar scrolling_text_cut[scrolling_text_display_length + 1];
        if(scrolling_text_display_length > 0 && scrolling_text_length > 0) {
            SugarSi start_index = scrolling_text_offset % scrolling_text_length;
            INTERNAL_sugar_utils_cut_scrolling_text_front(scrolling_text_whole, scrolling_text_cut, sizeof(scrolling_text_cut), scrolling_text_display_length, start_index);
            INTERNAL_sugar_utils_cut_scrolling_text_back(scrolling_text_cut, scrolling_text_cut, sizeof(scrolling_text_cut), scrolling_text_display_length);
        }
        INTERNAL_sugar_curses_clear();
        INTERNAL_sugar_curses_draw_header_SCCDIO
        (
            window_size.width,
            scrolling_text_cut,
            cdio_device_path,
            &cdio_device_path_length,
            cdio_device_speed
        );
        if(information_page == 1) {
            INTERNAL_sugar_curses_draw_information_SCCDIO
            (
                window_size.width,
                window_size.height
            );
        } else {
            INTERNAL_sugar_curses_draw_track_list_SCCDIO
            (
                window_size.width,
                window_size.height,
                &cdio_tracks,
                &cdio_times,
                &cdio_cdtext,
                &longest_track_cdtext_length,
                &tracks_to_list_on_current_page,
                &list_track_offset,
                &selected_track,
                &total_pages,
                &selected_page,
                &current_system_time_ms
            );
        }
        INTERNAL_sugar_curses_draw_footer_SCCDIO
        (
            window_size.width,
            window_size.height,
            &cdio_sectors,
            &cdio_times,
            &pulse_pactl,
            &active_track
        );
        INTERNAL_sugar_curses_refresh();
        usleep(16700); // ~60 FPS
    }
    return NULL;
}

void* INTERNAL_sugar_threads_cdio_main_loop_SCCDIO(void* arg) {
    SugarThreadContext *thread_ctx = (SugarThreadContext*)arg;
    SugarU8 error;
    SugarU8 running;
    SugarU8 paused;
    SugarU8 restart;
    SugarU8 seek;
    SugarU8 seek_direction;
    SugarU8 active_track;
    pthread_mutex_lock(&thread_ctx->mutex);
    SugarCDIOContext *cdio_ctx = thread_ctx->cdio_ctx;
    const SugarCDIOTracks cdio_tracks = thread_ctx->cdio_tracks;
    const SugarCDIOSectors cdio_sectors = thread_ctx->cdio_sectors;
    SugarPulseSimpleContext *pulse_ctx = thread_ctx->pulse_ctx;
    pthread_mutex_unlock(&thread_ctx->mutex);
    while(1) {
        pthread_mutex_lock(&thread_ctx->mutex);
        error = thread_ctx->error;
        running = thread_ctx->running;
        paused = thread_ctx->paused;
        restart = thread_ctx->restart;
        seek = thread_ctx->seek;
        seek_direction = thread_ctx->seek_direction;
        active_track = thread_ctx->active_track;
        pthread_mutex_unlock(&thread_ctx->mutex);
        if(running == 0) {
            break;
        }
        if(restart == 1) {
            if(INTERNAL_sugar_cdio_set_seek(cdio_ctx, *cdio_sectors.track_start) == -1) {
                error = 1;
                running = 0;
                break;
            }
            restart = 0;
            pthread_mutex_lock(&thread_ctx->mutex);
            thread_ctx->restart = restart;
            pthread_mutex_unlock(&thread_ctx->mutex);
        }
        if(active_track != *cdio_tracks.active) {
            if(INTERNAL_sugar_cdio_set_selected_track(cdio_ctx, active_track) == -1) {
                error = 1;
                running = 0;
                break;
            }
            pthread_mutex_lock(&thread_ctx->mutex);
            thread_ctx->active_track = active_track;
            pthread_mutex_unlock(&thread_ctx->mutex);
        }
        SugarS32 can_read = (*cdio_sectors.cd_current < *cdio_sectors.track_end);
        if(can_read == 0 && *cdio_sectors.cd_current == *cdio_sectors.track_end) {
            SugarU8 next_track = active_track + 1;
            if(next_track > *cdio_tracks.total) {
                next_track = 1;
            }
            if(INTERNAL_sugar_cdio_set_selected_track(cdio_ctx, next_track) == -1) {
                error = 1;
                running = 0;
                break;
            }
            pthread_mutex_lock(&thread_ctx->mutex);
            thread_ctx->active_track = next_track;
            pthread_mutex_unlock(&thread_ctx->mutex);
        }
        if(paused == 1) {
            usleep(5000);
            continue;
        }
        SugarUChar audio_buffer[SUGAR_CDIO_FRAMESIZE_RAW];
        if(INTERNAL_sugar_cdio_read_sectors(cdio_ctx, audio_buffer, 1) == -1) {
            error = 1;
            running = 0;
            break;
        }
        if(INTERNAL_sugar_pulse_simple_write_buffer(pulse_ctx, audio_buffer, sizeof(audio_buffer)) == -1) {
            error = 1;
            running = 0;
            break;
        }
        if(seek == 1) {
            SugarS32 seek_sector;
            if(seek_direction == 0) {
                seek_sector = *cdio_sectors.cd_current - 225;
                if(seek_sector < *cdio_sectors.track_start) {
                    seek_sector = *cdio_sectors.track_start;
                }
            } else {
                seek_sector = *cdio_sectors.cd_current + 225;
                if(seek_sector > *cdio_sectors.track_end) {
                    seek_sector = *cdio_sectors.track_end;
                }
            }
            if(INTERNAL_sugar_cdio_set_seek(cdio_ctx, seek_sector) == -1) {
                error = 1;
                running = 0;
                break;
            }
            seek = 0;
            seek_direction = 0;
            pthread_mutex_lock(&thread_ctx->mutex);
            thread_ctx->seek = seek;
            thread_ctx->seek_direction = seek_direction;
            pthread_mutex_unlock(&thread_ctx->mutex);
        } else {
            if(INTERNAL_sugar_cdio_set_seek(cdio_ctx, *cdio_sectors.cd_current + 1) == -1) {
                error = 1;
                running = 0;
                break;
            }
        }
        if(running == 0) {
            pthread_mutex_lock(&thread_ctx->mutex);
            thread_ctx->error = error;
            thread_ctx->running = running;
            pthread_mutex_unlock(&thread_ctx->mutex);
        }
    }
    return NULL;
}

/// SUGARCUBECDIO END ///
