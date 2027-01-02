// Blaz Bracko (ScriptoxD)
// 02.01.2027

#ifndef SUGAR_CDIO_H
#define SUGAR_CDIO_H

////////////////////////////////
// Internal compiler definitions
////////////////////////////////

#define SUGAR_CDIO_FRAMESIZE_RAW 2352

////////////////////////////
// Internal type definitions
////////////////////////////

typedef struct SugarCDIOContext SugarCDIOContext;

typedef struct SugarCDIOTracks {
    const SugarU8 *active;
    const SugarU8 *total;
} SugarCDIOTracks;

typedef struct SugarCDIOSectors {
    const SugarS32 *cd_total;
    const SugarS32 *cd_current;
    const SugarS32 *track_start;
    const SugarS32 *track_end;
    const SugarS32 *track_total;
    const SugarS32 *track_current;
} SugarCDIOSectors;

typedef struct SugarCDIOTimes {
    const SugarU8 *progress_percent;
    const SugarU64 *cd_total;
    const SugarU64 *cd_current;
    const SugarU64 *tracks_total[99];
    const SugarU64 *track_current;
} SugarCDIOTimes;

typedef struct SugarCDIOText {
    const SugarU8 *is_cdtext;
    const SugarSChar *release_artist;
    const SugarSChar *release_title;
    const SugarSChar *tracks_artists[99];
    const SugarSChar *tracks_titles[99];
} SugarCDIOText;

////////////////////////
// Internal API: Logging
////////////////////////

void INTERNAL_sugar_cdio_silence(void);

//////////////////////////
// Internal API: Utilities
//////////////////////////

SugarS32 INTERNAL_sugar_cdio_ms_to_sectors(SugarU64 ms);
SugarSize INTERNAL_sugar_cdio_sectors_to_bytes(SugarS32 sectors);

///////////////////////////////////
// Internal API: Context management
///////////////////////////////////

SugarCDIOContext *INTERNAL_sugar_cdio_create_context(void);
SugarS8 INTERNAL_sugar_cdio_kill_context(SugarCDIOContext *cdio_ctx, SugarU8 eject);
SugarS8 INTERNAL_sugar_cdio_reset_context(SugarCDIOContext *cdio_ctx);

////////////////////////
// Internal API: Getters
////////////////////////

const SugarSChar* INTERNAL_sugar_cdio_get_version(void);
const SugarSChar* INTERNAL_sugar_cdio_get_device_path(SugarCDIOContext *cdio_ctx);
const SugarU16* INTERNAL_sugar_cdio_get_device_speed(SugarCDIOContext *cdio_ctx);
SugarCDIOTracks INTERNAL_sugar_cdio_get_tracks(SugarCDIOContext *cdio_ctx);
SugarCDIOSectors INTERNAL_sugar_cdio_get_sectors(SugarCDIOContext *cdio_ctx);
SugarCDIOTimes INTERNAL_sugar_cdio_get_times(SugarCDIOContext *cdio_ctx);
SugarCDIOText INTERNAL_sugar_cdio_get_cd_text(SugarCDIOContext *cdio_ctx);

////////////////////////
// Internal API: Setters
////////////////////////

SugarS8 INTERNAL_sugar_cdio_set_device_path(SugarCDIOContext *cdio_ctx, const SugarSChar *device_path);
SugarS8 INTERNAL_sugar_cdio_set_selected_track(SugarCDIOContext *cdio_ctx, SugarU8 selected_track);
SugarS8 INTERNAL_sugar_cdio_set_seek(SugarCDIOContext *cdio_ctx, SugarS32 sector);

////////////////////////////////
// Internal API: CDIO operations
////////////////////////////////

SugarS8 INTERNAL_sugar_cdio_open_device(SugarCDIOContext *cdio_ctx);
SugarS8 INTERNAL_sugar_cdio_read_sectors(SugarCDIOContext *cdio_ctx, SugarUChar *audio_buffer, SugarU32 sectors);

#endif /* SUGAR_CDIO_H */
