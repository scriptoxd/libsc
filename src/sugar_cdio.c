// Blaz Bracko (ScriptoxD)
// 02.01.2027

////////////
// Libraries
////////////

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <linux/limits.h>
#include <cdio/cdio.h>
#include <cdio/logging.h>
#include <cdio/mmc_hl_cmds.h>

#include "sugar_types.h"
#include "sugar_cdio.h"

///////////////////////////
// Private type definitions
///////////////////////////

typedef cdio_log_level_t SugarCDIOLogLevel;

typedef CdIo_t SugarCDIODevice;

typedef discmode_t SugarCDIODiscMode;

typedef cdtext_t SugarCDIOCDText;

typedef struct SugarCDIOContext {
    SugarU8 progress__percent;
    SugarU64 ms__total__cd;
    SugarU64 ms__current__cd;
    SugarU64 ms__total__tracks[99];
    SugarU64 ms__current__track;
    SugarU8 cdtext__is__cdtext;
    SugarSChar cdtext__artist__release[128];
    SugarSChar cdtext__title__release[128];
    SugarSChar cdtext__artist__tracks[99][128];
    SugarSChar cdtext__title__tracks[99][128];
    SugarSChar device__path[PATH_MAX];
    SugarCDIODevice* device__handle;
    SugarU16 device__speed;
    SugarU8 track__active;
    SugarU8 track__total;
    SugarS32 lsn__total__cd;
    SugarS32 lsn__current__cd;
    SugarS32 lsn__start__track;
    SugarS32 lsn__end__track;
    SugarS32 lsn__total__track;
    SugarS32 lsn__current__track;
} SugarCDIOContext;

//////////////////
// Private helpers
//////////////////

static void PRIVATE_sugar_cdio_zeromem_context(SugarCDIOContext *cdio_ctx) {
    cdio_ctx->cdtext__is__cdtext = 0;
    cdio_ctx->progress__percent = 0;
    cdio_ctx->ms__total__cd = 0;
    cdio_ctx->ms__current__cd = 0;
    cdio_ctx->ms__current__track = 0;
    cdio_ctx->track__active = 0;
    cdio_ctx->track__total = 0;
    cdio_ctx->lsn__total__cd = 0;
    cdio_ctx->lsn__current__cd = 0;
    cdio_ctx->lsn__start__track = 0;
    cdio_ctx->lsn__end__track = 0;
    cdio_ctx->lsn__total__track = 0;
    cdio_ctx->lsn__current__track = 0;
    memset(cdio_ctx->ms__total__tracks, 0, sizeof(cdio_ctx->ms__total__tracks));
    memset(cdio_ctx->cdtext__artist__release, 0, sizeof(cdio_ctx->cdtext__artist__release));
    memset(cdio_ctx->cdtext__title__release, 0, sizeof(cdio_ctx->cdtext__title__release));
    memset(cdio_ctx->cdtext__artist__tracks, 0, sizeof(cdio_ctx->cdtext__artist__tracks));
    memset(cdio_ctx->cdtext__title__tracks, 0, sizeof(cdio_ctx->cdtext__title__tracks));
    memset(cdio_ctx->device__path, 0, sizeof(cdio_ctx->device__path));
}

static void PRIVATE_sugar_cdio_silence_cdio_logs(SugarCDIOLogLevel log_level, const SugarSChar log_message[]) {
    (void)log_level;
    (void)log_message;
}

////////////////////////
// Internal API: Logging
////////////////////////

void INTERNAL_sugar_cdio_silence(void) {
    cdio_log_set_handler(PRIVATE_sugar_cdio_silence_cdio_logs);
}

//////////////////////////
// Internal API: Utilities
//////////////////////////

SugarS32 INTERNAL_sugar_cdio_ms_to_sectors(SugarU64 ms) {
    SugarU64 seconds = ms / 1000;
    if(seconds > INT32_MAX / CDIO_CD_FRAMES_PER_SEC) {
        return -1;
    }
    SugarU64 sectors = seconds * CDIO_CD_FRAMES_PER_SEC + ((ms % 1000) * CDIO_CD_FRAMES_PER_SEC + 999) / 1000;
    if(sectors > INT32_MAX) {
        return -1;
    }
    return (SugarS32)sectors;
}

SugarSize INTERNAL_sugar_cdio_sectors_to_bytes(SugarS32 sectors) {
    if(sectors == 0) {
        return 0;
    }
    if(sectors != 0 && SIZE_MAX / sectors < CDIO_CD_FRAMESIZE_RAW) {
        return 0;
    }
    return (SugarSize)sectors * CDIO_CD_FRAMESIZE_RAW;
}

///////////////////////////////////
// Internal API: Context management
///////////////////////////////////

SugarCDIOContext *INTERNAL_sugar_cdio_create_context(void) {
    SugarCDIOContext *cdio_ctx = calloc(1, sizeof(*cdio_ctx));
    if(cdio_ctx == NULL) {
        return NULL;
    }
    cdio_ctx->device__handle = NULL;
    return cdio_ctx;
}

SugarS8 INTERNAL_sugar_cdio_kill_context(SugarCDIOContext *cdio_ctx, SugarU8 eject) {
    if(cdio_ctx == NULL) {
        return -1;
    }
    if(cdio_ctx->device__handle) {
        if(eject == 1) {
            if(cdio_eject_media(&cdio_ctx->device__handle) != 0) {
                cdio_destroy(cdio_ctx->device__handle);
                cdio_ctx->device__handle = NULL;
            }
        } else {
            cdio_destroy(cdio_ctx->device__handle);
            cdio_ctx->device__handle = NULL;
        }
    }
    PRIVATE_sugar_cdio_zeromem_context(cdio_ctx);
    free(cdio_ctx);
    return 0;
}

SugarS8 INTERNAL_sugar_cdio_reset_context(SugarCDIOContext *cdio_ctx) {
    if(cdio_ctx == NULL) {
        return -1;
    }
    if(cdio_ctx->device__handle) {
        cdio_destroy(cdio_ctx->device__handle);
        cdio_ctx->device__handle = NULL;
    }
    PRIVATE_sugar_cdio_zeromem_context(cdio_ctx);
    return 0;
}

////////////////////////
// Internal API: Getters
////////////////////////

const SugarSChar* INTERNAL_sugar_cdio_get_version(void) {
    return CDIO_VERSION;
}

const SugarSChar* INTERNAL_sugar_cdio_get_device_path(SugarCDIOContext *cdio_ctx) {
    if(cdio_ctx == NULL) {
        return NULL;
    }
    return cdio_ctx->device__path;
}

const SugarU16* INTERNAL_sugar_cdio_get_device_speed(SugarCDIOContext *cdio_ctx) {
    if(cdio_ctx == NULL) {
        return NULL;
    }
    return &cdio_ctx->device__speed;
}

SugarCDIOTracks INTERNAL_sugar_cdio_get_tracks(SugarCDIOContext *cdio_ctx) {
    SugarCDIOTracks tracks = {0};
    if(cdio_ctx == NULL) {
        return tracks;
    }
    tracks.active = &cdio_ctx->track__active;
    tracks.total = &cdio_ctx->track__total;
    return tracks;
}

SugarCDIOSectors INTERNAL_sugar_cdio_get_sectors(SugarCDIOContext *cdio_ctx) {
    SugarCDIOSectors sectors = {0};
    if(cdio_ctx == NULL) {
        return sectors;
    }
    sectors.cd_total = &cdio_ctx->lsn__total__cd;
    sectors.cd_current = &cdio_ctx->lsn__current__cd;
    sectors.track_start = &cdio_ctx->lsn__start__track;
    sectors.track_end = &cdio_ctx->lsn__end__track;
    sectors.track_total = &cdio_ctx->lsn__total__track;
    sectors.track_current = &cdio_ctx->lsn__current__track;
    return sectors;
}

SugarCDIOTimes INTERNAL_sugar_cdio_get_times(SugarCDIOContext *cdio_ctx) {
    SugarCDIOTimes time = {0};
    if(cdio_ctx == NULL) {
        return time;
    }
    time.progress_percent = &cdio_ctx->progress__percent;
    time.cd_total = &cdio_ctx->ms__total__cd;
    time.cd_current = &cdio_ctx->ms__current__cd;
    time.track_current = &cdio_ctx->ms__current__track;
    for(SugarU8 i = 0; i < cdio_ctx->track__total; i++) {
        time.tracks_total[i] = &cdio_ctx->ms__total__tracks[i];
    }
    for(SugarU8 i = cdio_ctx->track__total; i < 99; i++) {
        time.tracks_total[i] = NULL;
    }
    return time;
}

SugarCDIOText INTERNAL_sugar_cdio_get_cd_text(SugarCDIOContext *cdio_ctx) {
    SugarCDIOText cdtext = {0};
    if(cdio_ctx == NULL) {
        return cdtext;
    }
    cdtext.is_cdtext = &cdio_ctx->cdtext__is__cdtext;
    cdtext.release_artist = (const SugarSChar*)cdio_ctx->cdtext__artist__release;
    cdtext.release_title = (const SugarSChar*)cdio_ctx->cdtext__title__release;
    for(SugarU8 i = 0; i < cdio_ctx->track__total; i++) {
        cdtext.tracks_artists[i] = cdio_ctx->cdtext__artist__tracks[i];
        cdtext.tracks_titles[i] = cdio_ctx->cdtext__title__tracks[i];
    }
    for(SugarU8 i = cdio_ctx->track__total; i < 99; i++) {
        cdtext.tracks_artists[i] = NULL;
        cdtext.tracks_titles[i] = NULL;
    }
    return cdtext;
}

////////////////////////
// Internal API: Setters
////////////////////////

SugarS8 INTERNAL_sugar_cdio_set_device_path(SugarCDIOContext *cdio_ctx, const SugarSChar *device_path) {
    if(cdio_ctx == NULL) {
        return -1;
    }
    if(device_path == NULL) {
        return -1;
    }
    if(strlen(device_path) >= sizeof(cdio_ctx->device__path)) {
        return -1;
    }
    if(access(device_path, F_OK) != 0) {
        return -1;
    }
    snprintf(cdio_ctx->device__path, sizeof(cdio_ctx->device__path), "%s", device_path);
    return 0;
}

SugarS8 INTERNAL_sugar_cdio_set_selected_track(SugarCDIOContext *cdio_ctx, SugarU8 selected_track) {
    if(cdio_ctx == NULL) {
        return -1;
    }
    if(cdio_ctx->device__handle == NULL) {
        return -1;
    }
    if(selected_track < 1 || selected_track > cdio_ctx->track__total) {
        return -1;
    }
    SugarS32 start_sector = cdio_get_track_lsn(cdio_ctx->device__handle, selected_track);
    SugarS32 end_sector = cdio_get_track_last_lsn(cdio_ctx->device__handle, selected_track);
    if(start_sector == CDIO_INVALID_LSN || end_sector == CDIO_INVALID_LSN) {
        return -1;
    }
    cdio_ctx->track__active = selected_track;
    cdio_ctx->lsn__start__track = start_sector;
    cdio_ctx->lsn__end__track = end_sector;
    cdio_ctx->lsn__total__track = end_sector - start_sector + 1;
    cdio_ctx->lsn__current__track = 0;
    cdio_ctx->lsn__current__cd = start_sector + cdio_ctx->lsn__current__track;
    cdio_ctx->ms__current__cd = (cdio_ctx->lsn__current__cd / CDIO_CD_FRAMES_PER_SEC) * 1000;
    cdio_ctx->ms__current__track = 0;
    cdio_ctx->progress__percent = 0;
    return 0;
}

SugarS8 INTERNAL_sugar_cdio_set_seek(SugarCDIOContext *cdio_ctx, SugarS32 sector) {
    if(cdio_ctx == NULL) {
        return -1;
    }
    if(sector < cdio_ctx->lsn__start__track || sector > cdio_ctx->lsn__end__track) {
        return -1;
    }
    cdio_ctx->lsn__current__cd = sector;
    cdio_ctx->lsn__current__track = (sector - cdio_ctx->lsn__start__track) + 1;
    cdio_ctx->ms__current__cd = (cdio_ctx->lsn__current__cd / CDIO_CD_FRAMES_PER_SEC) * 1000;
    cdio_ctx->ms__current__track = (cdio_ctx->lsn__current__track / CDIO_CD_FRAMES_PER_SEC) * 1000;
    cdio_ctx->progress__percent = ((100.0 * cdio_ctx->lsn__current__track) / cdio_ctx->lsn__total__track);
    return 0;
}

////////////////////////////////
// Internal API: CDIO operations
////////////////////////////////

SugarS8 INTERNAL_sugar_cdio_open_device(SugarCDIOContext *cdio_ctx) {
    if(cdio_ctx == NULL) {
        return -1;
    }
    if(cdio_ctx->device__handle != NULL) {
        return -1;
    }
    if(cdio_ctx->device__path[0] == '\0') {
        return -1;
    }
    SugarCDIODevice *device = cdio_open(cdio_ctx->device__path, DRIVER_UNKNOWN);
    if(device == NULL) {
        return -1;
    }
    if(cdio_set_speed(device, 24) != DRIVER_OP_SUCCESS) {
        cdio_destroy(device);
        return -1;
    }
    SugarUChar mode_page[256] = {0};
    if(mmc_mode_sense(device, mode_page, sizeof(mode_page), 0x2A) != DRIVER_OP_SUCCESS) {
        cdio_destroy(device);
        return -1;
    }
    SugarU16 block_description_size = (mode_page[6] << 8) | mode_page[7];
    SugarU8 *page_2a = mode_page + 8 + block_description_size;
    SugarU16 current_speed_kbps = ((page_2a[14] << 8) | page_2a[15]);
    SugarU16 device_speed = current_speed_kbps / 176;
    SugarCDIODiscMode disc = cdio_get_discmode(device);
    if(disc == CDIO_DISC_MODE_NO_INFO || disc == CDIO_DISC_MODE_ERROR) {
        cdio_destroy(device);
        return -1;
    }
    if(disc != CDIO_DISC_MODE_CD_DA) {
        cdio_destroy(device);
        return -1;
    }
    SugarU8 track_count = cdio_get_num_tracks(device);
    if(track_count == CDIO_INVALID_TRACK) {
        cdio_destroy(device);
        return -1;
    }
    SugarS32 total_lsns = cdio_get_disc_last_lsn(device);
    if(total_lsns == CDIO_INVALID_LSN) {
        cdio_destroy(device);
        return -1;
    }
    memset(cdio_ctx->cdtext__artist__release, 0, sizeof(cdio_ctx->cdtext__artist__release));
    memset(cdio_ctx->cdtext__title__release, 0, sizeof(cdio_ctx->cdtext__title__release));
    for(SugarSize i = 0; i < sizeof(cdio_ctx->cdtext__artist__tracks) / sizeof(cdio_ctx->cdtext__artist__tracks[0]); i++) {
        memset(cdio_ctx->cdtext__artist__tracks[i], 0, sizeof(cdio_ctx->cdtext__artist__tracks[i]));
        memset(cdio_ctx->cdtext__title__tracks[i], 0, sizeof(cdio_ctx->cdtext__title__tracks[i]));
    }
    SugarCDIOCDText *cdtext = cdio_get_cdtext(device);
    if(cdtext == NULL) {
        cdio_ctx->cdtext__is__cdtext = 0;
        snprintf(cdio_ctx->cdtext__artist__release, sizeof(cdio_ctx->cdtext__artist__release), "%s", "Unknown Artist");
        snprintf(cdio_ctx->cdtext__title__release, sizeof(cdio_ctx->cdtext__title__release), "%s", "Unknown Title");
        snprintf(cdio_ctx->cdtext__artist__tracks[0], sizeof(cdio_ctx->cdtext__artist__tracks[0]), "%s", "Unknown Artist");
        snprintf(cdio_ctx->cdtext__title__tracks[0], sizeof(cdio_ctx->cdtext__title__tracks[0]), "%s", "Unknown Title");
        for(SugarU8 i = 1; i < track_count + 1; i++) {
            snprintf(cdio_ctx->cdtext__artist__tracks[i - 1], sizeof(cdio_ctx->cdtext__artist__tracks[i - 1]), "%s", "Unknown Artist");
            snprintf(cdio_ctx->cdtext__title__tracks[i - 1], sizeof(cdio_ctx->cdtext__title__tracks[i - 1]), "%s", "Unknown Title");
        }
        for(SugarU8 i = track_count; i < 99; i++) {
            cdio_ctx->cdtext__artist__tracks[i][0] = '\0';
            cdio_ctx->cdtext__title__tracks[i][0] = '\0';
        }
    } else {
        cdio_ctx->cdtext__is__cdtext = 1;
        const SugarSChar *release_artist = cdtext_get_const(cdtext, CDTEXT_FIELD_PERFORMER, 0);
        const SugarSChar *release_title = cdtext_get_const(cdtext, CDTEXT_FIELD_TITLE, 0);
        snprintf(cdio_ctx->cdtext__artist__release, sizeof(cdio_ctx->cdtext__artist__release), "%s", release_artist ? release_artist : "Unknown Artist");
        snprintf(cdio_ctx->cdtext__title__release, sizeof(cdio_ctx->cdtext__title__release), "%s", release_title ? release_title : "Unknown Title");
        for(SugarU8 i = 1; i < track_count + 1; i++) {
            const SugarSChar *track_artist = cdtext_get_const(cdtext, CDTEXT_FIELD_PERFORMER, i);
            const SugarSChar *track_title = cdtext_get_const(cdtext, CDTEXT_FIELD_TITLE, i);
            snprintf(cdio_ctx->cdtext__artist__tracks[i - 1], sizeof(cdio_ctx->cdtext__artist__tracks[i - 1]), "%s", track_artist ? track_artist : "Unknown Artist");
            snprintf(cdio_ctx->cdtext__title__tracks[i - 1], sizeof(cdio_ctx->cdtext__title__tracks[i - 1]), "%s", track_title ? track_title : "Unknown Title");
        }
        for(SugarU8 i = track_count; i < 99; i++) {
            cdio_ctx->cdtext__artist__tracks[i][0] = '\0';
            cdio_ctx->cdtext__title__tracks[i][0] = '\0';
        }
    }
    for(SugarU8 i = 1; i < track_count + 1; i++) {
        SugarS32 start_sector = cdio_get_track_lsn(device, i);
        SugarS32 end_sector = cdio_get_track_last_lsn(device, i);
        if(start_sector == CDIO_INVALID_LSN || end_sector == CDIO_INVALID_LSN) {
            cdio_destroy(device);
            return -1;
        }
        cdio_ctx->ms__total__tracks[i - 1] = ((end_sector - start_sector + 1) / CDIO_CD_FRAMES_PER_SEC) * 1000;
    }
    for(SugarU8 i = track_count; i < 99; i++) {
        cdio_ctx->ms__total__tracks[i] = 0;
    }
    cdio_ctx->device__speed = device_speed;
    cdio_ctx->track__total = track_count;
    cdio_ctx->lsn__total__cd = total_lsns;
    cdio_ctx->lsn__current__cd = 0;
    cdio_ctx->ms__total__cd = (total_lsns / CDIO_CD_FRAMES_PER_SEC) * 1000;
    cdio_ctx->device__handle = device;
    return 0;
}

SugarS8 INTERNAL_sugar_cdio_read_sectors(SugarCDIOContext *cdio_ctx, SugarUChar *audio_buffer, SugarU32 sectors) {
    if(cdio_ctx == NULL) {
        return -1;
    }
    if(audio_buffer == NULL) {
        return -1;
    }
    if(cdio_ctx->device__handle == NULL) {
        return -1;
    }
    if(sectors == 0) {
        return -1;
    }
    if(cdio_ctx->lsn__current__cd == CDIO_INVALID_LSN) {
        return -1;
    }
    if(cdio_ctx->lsn__current__cd < cdio_ctx->lsn__start__track || cdio_ctx->lsn__current__cd > cdio_ctx->lsn__end__track) {
        return -1;
    }
    if(cdio_read_audio_sectors(cdio_ctx->device__handle, audio_buffer, cdio_ctx->lsn__current__cd, sectors) != DRIVER_OP_SUCCESS) {
        return -1;
    }
    return 0;
}
