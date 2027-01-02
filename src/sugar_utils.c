// Blaz Bracko (ScriptoxD)
// 02.01.2027

////////////
// Libraries
////////////

#include <stdio.h>
#include <string.h>
#include <inttypes.h>
#include <time.h>

#include "sugar_types.h"

///////////////////////////
// Private type definitions
///////////////////////////

typedef struct timespec SugarTimespec;

typedef time_t SugarTime;

typedef struct tm SugarTimeDetail;

////////////////////////////////
// Internal API: Time operations
////////////////////////////////

SugarU64 INTERNAL_sugar_utils_get_local_ms_since_midnight() {
    SugarTimespec ts;
    timespec_get(&ts, TIME_UTC);
    SugarTime s_utc = ts.tv_sec;
    SugarTimeDetail local_tm;
    localtime_r(&s_utc, &local_tm);
    SugarU64 ms_remainder = (SugarU64)(ts.tv_nsec / UINT64_C(1000000));
    return ((SugarU64)local_tm.tm_hour * UINT64_C(3600000)) + ((SugarU64)local_tm.tm_min * UINT64_C(60000)) + ((SugarU64)local_tm.tm_sec * UINT64_C(1000)) + ms_remainder;
}

void INTERNAL_sugar_utils_ms_to_mmss(SugarU64 ms, SugarSChar *buffer, SugarSize buffer_size) {
    SugarU64 total_s = ms / 1000;
    SugarU64 remaining_m = total_s / 60;
    if(buffer_size != 6 || remaining_m > 59) {
        snprintf(buffer, buffer_size, "??:??");
        return;
    }
    SugarU64 remaining_s = total_s % 60;
    snprintf(buffer, buffer_size, "%02" PRIu64 ":%02" PRIu64, remaining_m, remaining_s);
}

void INTERNAL_sugar_utils_ms_to_hhmmss(SugarU64 ms, SugarSChar *buffer, SugarSize buffer_size) {
    SugarU64 total_s = (ms / 1000) % (24UL * 60UL * 60UL);
    SugarU64 remaining_h = total_s / 3600;
    if(buffer_size != 9 || remaining_h > 99) {
        snprintf(buffer, buffer_size, "??:??:??");
        return;
    }
    SugarU64 remaining_m = (total_s % 3600) / 60;
    SugarU64 remaining_s = total_s % 60;
    snprintf(buffer, buffer_size, "%02" PRIu64 ":%02" PRIu64 ":%02" PRIu64, remaining_h, remaining_m, remaining_s);
}

//////////////////////////////////////////
// Internal API: Scrolling text operations
//////////////////////////////////////////

void INTERNAL_sugar_utils_cut_scrolling_text_front(const SugarSChar *input_buffer, SugarSChar *output_buffer, SugarSize output_buffer_size, SugarSize max_length, SugarSi start_index) {
    if(output_buffer_size == 0) {
        return;
    }
    if(max_length == 0 || max_length >= output_buffer_size) {
        max_length = output_buffer_size - 1;
    }
    SugarSize input_length = strlen(input_buffer);
    if(start_index < 0 || input_length == 0) {
        output_buffer[0] = '\0';
        return;
    }
    SugarSize normalized_start = (SugarSize)start_index % input_length;
    for(SugarSize output_index = 0; output_index < max_length; output_index++) {
        output_buffer[output_index] = input_buffer[(normalized_start + output_index) % input_length];
    }
    output_buffer[max_length] = '\0';
}

void INTERNAL_sugar_utils_cut_scrolling_text_back(const SugarSChar *input_buffer, SugarSChar *output_buffer, SugarSize output_buffer_size, SugarSize max_length) {
    if(output_buffer_size == 0) {
        return;
    }
    if(max_length == 0 || max_length >= output_buffer_size) {
        max_length = output_buffer_size - 1;
    }
    SugarSize input_length = strlen(input_buffer);
    if(input_length == 0) {
        output_buffer[0] = '\0';
        return;
    }
    SugarSize start_index = (input_length - (max_length % input_length)) % input_length;
    for(SugarSize output_index = 0; output_index < max_length; output_index++) {
        output_buffer[output_index] = input_buffer[(start_index + output_index) % input_length];
    }
    output_buffer[max_length] = '\0';
}

//////////////////////////////////////
// Internal API: Track list operations
//////////////////////////////////////

/// SUGARCUBECDIO START ///

void INTERNAL_sugar_utils_format_track_list_item_SCCDIO(SugarSize width, SugarU8 track, const SugarSChar *track_length_mmss, const SugarSChar *track_artist, const SugarSChar *track_title, SugarSChar *buffer, SugarSize buffer_size) {
    if(buffer == NULL || buffer_size == 0 || width == 0) {
        return;
    }
    const SugarSChar *title = track_title;
    const SugarSChar *artist = track_artist;
    const SugarSChar *duration = track_length_mmss;
    SugarSChar prefix[32];
    SugarSChar suffix[32];
    snprintf(prefix, sizeof(prefix), " Track %02d : ", (SugarSi)track);
    snprintf(suffix, sizeof(suffix), " : %s ", duration);
    SugarSize prefix_length = strlen(prefix);
    SugarSize suffix_length = strlen(suffix);
    if(prefix_length + suffix_length + 3 > width) {
        buffer[0] = '\0';
        return;
    }
    SugarSize text_width = width - prefix_length - suffix_length - 3;
    SugarSize title_length = strlen(title);
    SugarSize artist_length = strlen(artist);
    SugarSize title_used = title_length;
    if(title_used > text_width / 2) {
        title_used = text_width / 2;
    }
    SugarSize artist_used = artist_length;
    if(artist_used > text_width - title_used) {
        artist_used = text_width - title_used;
    }
    SugarSize remaining = text_width - title_used - artist_used;
    if(remaining > 0 && title_used < title_length) {
        SugarSize extra = title_length - title_used;
        if(extra > remaining) {
            extra = remaining;
        }
        title_used += extra;
        remaining -= extra;
    }
    if(remaining > 0 && artist_used < artist_length) {
        SugarSize extra = artist_length - artist_used;
        if(extra > remaining) {
            extra = remaining;
        }
        artist_used += extra;
    }
    SugarSize padding = width - prefix_length - suffix_length - title_used - artist_used - 3;
    SugarSize left_padding = padding / 2;
    SugarSize right_padding = padding - left_padding;
    snprintf(buffer, buffer_size, "%s%*s%.*s - %.*s%*s%s", prefix, (SugarSi)left_padding, "", (SugarSi)title_used, title, (SugarSi)artist_used, artist, (SugarSi)right_padding, "", suffix);
}

/// SUGARCUBECDIO END ///
