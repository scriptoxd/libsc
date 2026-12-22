// Blaz Bracko (ScriptoxD)
// 22.12.2026

#ifndef SUGAR_CDIO_H
#define SUGAR_CDIO_H

//////////////////////////////
// Public compiler definitions
//////////////////////////////

/// @brief Frame size for a single CD audio sector.
#define SUGAR_CDIO_FRAMESIZE_RAW 2352

//////////////////////////
// Public type definitions
//////////////////////////

/// @brief Opaque structure for CDIO operations.
typedef struct SugarCDIOContext SugarCDIOContext;

/// @brief Represents the track information of the CD.
/// @param active Pointer to the active track number.
/// @param total Pointer to the total number of tracks.
typedef struct SugarCDIOTracks {
    const SugarU8 *active;
    const SugarU8 *total;
} SugarCDIOTracks;

/// @brief Represents the sector information of the CD.
/// @param cd_total Pointer to the total number of CD sectors.
/// @param cd_current Pointer to the current CD sector.
/// @param track_start Pointer to the starting sector of the current track.
/// @param track_end Pointer to the ending sector of the current track.
/// @param track_total Pointer to the total number of sectors in the current track.
/// @param track_current Pointer to the current sector within the current track.
typedef struct SugarCDIOSectors {
    const SugarS32 *cd_total;
    const SugarS32 *cd_current;
    const SugarS32 *track_start;
    const SugarS32 *track_end;
    const SugarS32 *track_total;
    const SugarS32 *track_current;
} SugarCDIOSectors;

/// @brief Represents the time information of the CD.
/// @param progress_percent Pointer to the playback progress percentage.
/// @param cd_total Pointer to the total CD time in milliseconds.
/// @param cd_current Pointer to the current CD time in milliseconds.
/// @param tracks_total Array of pointers to the total time of each track in milliseconds.
/// @param track_current Pointer to the current track time in milliseconds.
typedef struct SugarCDIOTimes {
    const SugarU8 *progress_percent;
    const SugarU64 *cd_total;
    const SugarU64 *cd_current;
    const SugarU64 *tracks_total[99];
    const SugarU64 *track_current;
} SugarCDIOTimes;

/// @brief Represents the CD-Text information of the CD.
/// @param is_cdtext Pointer to a flag indicating if CD-Text is available.
/// @param release_artist Pointer to the release artist string.
/// @param release_title Pointer to the release title string.
/// @param tracks_artists Array of pointers to the track artist strings.
/// @param tracks_titles Array of pointers to the track title strings.
typedef struct SugarCDIOText {
    const SugarU8 *is_cdtext;
    const SugarChar *release_artist;
    const SugarChar *release_title;
    const SugarChar *tracks_artists[99];
    const SugarChar *tracks_titles[99];
} SugarCDIOText;

///////////////
// API: Logging
///////////////

/// @brief Silences CDIO logs.
void sugar_cdio_silence();

//////////////////////////
// API: Context management
//////////////////////////

/// @brief Creates a new CDIO context.
/// @return Pointer to the newly created context, or NULL on failure.
SugarCDIOContext *sugar_cdio_create_context();

/// @brief Kills the given CDIO context.
/// @param cdio_ctx Pointer to the context to kill.
/// @param eject Whether to eject the media before killing the context [0 = no, 1 = yes].
/// @return 0 on success, -1 on failure.
SugarS8 sugar_cdio_kill_context(SugarCDIOContext *cdio_ctx, SugarU8 eject);

/// @brief Resets the given CDIO context.
/// @param cdio_ctx Pointer to the context to reset.
/// @return 0 on success, -1 on failure.
SugarS8 sugar_cdio_reset_context(SugarCDIOContext *cdio_ctx);

///////////////
// API: Getters
///////////////

/// @brief Gets the version of the CDIO library compiled in this build.
/// @return Pointer to the version string.
const SugarChar* sugar_cdio_get_version();

/// @brief Gets the device path of the given CDIO context.
/// @param cdio_ctx Pointer to the CDIO context.
/// @return Pointer to the device path string, or NULL if the context is invalid.
const SugarChar* sugar_cdio_get_device_path(SugarCDIOContext *cdio_ctx);

/// @brief Gets the device speed of the given CDIO context.
/// @param cdio_ctx Pointer to the CDIO context.
/// @return Pointer to the device speed, or NULL if the context is invalid.
const SugarU16* sugar_cdio_get_device_speed(SugarCDIOContext *cdio_ctx);

/// @brief Gets the track information of the given CDIO context.
/// @param cdio_ctx Pointer to the CDIO context.
/// @return Structure containing track information.
SugarCDIOTracks sugar_cdio_get_tracks(SugarCDIOContext *cdio_ctx);

/// @brief Gets the sector information of the given CDIO context.
/// @param cdio_ctx Pointer to the CDIO context.
/// @return Structure containing sector information.
SugarCDIOSectors sugar_cdio_get_sectors(SugarCDIOContext *cdio_ctx);

/// @brief Gets the time information of the given CDIO context.
/// @param cdio_ctx Pointer to the CDIO context.
/// @return Structure containing time information.
SugarCDIOTimes sugar_cdio_get_times(SugarCDIOContext *cdio_ctx);

/// @brief Gets the CD-Text information of the given CDIO context.
/// @param cdio_ctx Pointer to the CDIO context.
/// @return Structure containing CD-Text information.
SugarCDIOText sugar_cdio_get_cd_text(SugarCDIOContext *cdio_ctx);

///////////////
// API: Setters
///////////////

/// @brief Sets the device path of the given CDIO context.
/// @param cdio_ctx Pointer to the CDIO context.
/// @param path Pointer to the new device path string.
/// @return 0 on success, -1 on failure.
SugarS8 sugar_cdio_set_device_path(SugarCDIOContext *cdio_ctx, const SugarChar *path);

/// @brief Sets the selected track of the given CDIO context.
/// @param cdio_ctx Pointer to the CDIO context.
/// @param track The track number to select.
/// @return 0 on success, -1 on failure.
SugarS8 sugar_cdio_set_selected_track(SugarCDIOContext *cdio_ctx, SugarU8 track);

/// @brief Seeks to the specified sector in the given CDIO context.
/// @param cdio_ctx Pointer to the CDIO context.
/// @param sector The sector number to seek to.
/// @return 0 on success, -1 on failure.
SugarS8 sugar_cdio_set_seek(SugarCDIOContext *cdio_ctx, SugarS32 sector);

//////////////////
// API: Operations
//////////////////

/// @brief Opens the CDIO device associated with the given context.
/// @param cdio_ctx Pointer to the CDIO context.
/// @return 0 on success, -1 on failure.
SugarS8 sugar_cdio_open_device(SugarCDIOContext *cdio_ctx);

/// @brief Reads a sector from the CDIO device associated with the given context into the provided buffer.
/// @param cdio_ctx Pointer to the CDIO context.
/// @param buffer Pointer to the buffer to store the read data.
/// @param buffer_size Size of the buffer in bytes.
/// @return 0 on success, -1 on failure.
SugarS8 sugar_cdio_read_sector(SugarCDIOContext *cdio_ctx, SugarChar *buffer, SugarSize buffer_size);

#endif /* SUGAR_CDIO_H */
