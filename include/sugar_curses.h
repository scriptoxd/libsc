// Blaz Bracko (ScriptoxD)
// 22.12.2026

#ifndef SUGAR_CURSES_H
#define SUGAR_CURSES_H

////////////
// Libraries
////////////

#include "sugar_cdio.h"
#include "sugar_pulse_simple.h"

//////////////////////////////
// Public compiler definitions
//////////////////////////////

/// @brief Key code for the '0' key.
#define SUGAR_CURSES_INPUT__KEY_0 48
/// @brief Key code for the '1' key.
#define SUGAR_CURSES_INPUT__KEY_1 49
/// @brief Key code for the '2' key.
#define SUGAR_CURSES_INPUT__KEY_2 50
/// @brief Key code for the '9' key.
#define SUGAR_CURSES_INPUT__KEY_9 57

/// @brief Key code for the 'Q' key.
#define SUGAR_CURSES_INPUT__KEY_Q 81
/// @brief Key code for the 'E' key.
#define SUGAR_CURSES_INPUT__KEY_E 69
/// @brief Key code for the 'R' key.
#define SUGAR_CURSES_INPUT__KEY_R 82
/// @brief Key code for the 'I' key.
#define SUGAR_CURSES_INPUT__KEY_I 73
/// @brief Key code for the 'P' key.
#define SUGAR_CURSES_INPUT__KEY_P 80

/// @brief Key code for the Enter key.
#define SUGAR_CURSES_INPUT__KEY_ENTER 13
/// @brief Key code for the Space key.
#define SUGAR_CURSES_INPUT__KEY_SPACE 32
/// @brief Key code for the Up arrow key.
#define SUGAR_CURSES_INPUT__KEY_UP 38
/// @brief Key code for the Down arrow key.
#define SUGAR_CURSES_INPUT__KEY_DOWN 40
/// @brief Key code for the Left arrow key.
#define SUGAR_CURSES_INPUT__KEY_LEFT 37
/// @brief Key code for the Right arrow key.
#define SUGAR_CURSES_INPUT__KEY_RIGHT 39

//////////////////////////
// Public type definitions
//////////////////////////

/// @brief Represents the size of the terminal window.
/// @param width The width of the window.
/// @param height The height of the window.
typedef struct SugarCursesWindowSize {
    SugarSi width;
    SugarSi height;
} SugarCursesWindowSize;

///////////////////////////
// API: Lifetime management
///////////////////////////

/// @brief Initializes the curses library and sets up the terminal for input handling.
/// @return 0 on success, -1 on failure.
SugarS8 sugar_curses_create();

/// @brief Terminates the curses library and restores the terminal to its normal state.
/// @return 0 on success, -1 on failure.
SugarS8 sugar_curses_kill();

//////////////////////
// API: Input handling
//////////////////////

/// @brief Polls for user input.
/// @return A key code on success, -1 on failure.
SugarS8 sugar_curses_poll_input();

///////////////
// API: Getters
///////////////

/// @brief Gets the version of the curses library compiled in this build.
/// @return Pointer to the version string.
const SugarChar* sugar_curses_get_version();

/// @brief Gets the current size of the terminal window.
/// @return Structure containing the width and height of the terminal window.
SugarCursesWindowSize sugar_curses_get_window_size();

//////////////////
// API: Operations
//////////////////

/// @brief Clears the terminal window.
void sugar_curses_clear();

/// @brief Refreshes the terminal window to reflect any changes made.
void sugar_curses_refresh();

// Yeah, I hate multi-line function definitions too, but here we are.
// I know, it's ugly, but it keeps the code readable and avoids horizontal scrolling.
// If you don't like it, send your complaints to <blaz.bracko@scriptoxd.net> and I'll happily ignore them.

/// SUGARCUBECDIO START ///

/// @brief Draws the logo for the SugarCubeCDIO TUI interface. Call this when loading.
/// @param max_x The maximum width of the terminal window.
/// @param max_y The maximum height of the terminal window.
/// @param exiting Indicates whether SugarCubeCDIO is exiting (1) or loading (0).
void sugar_curses_draw_logo_sccdio
(
    SugarSi max_x,
    SugarSi max_y,
    SugarU8 exiting
);

/// @brief Draws the header section for the SugarCubeCDIO TUI interface.
/// @param max_x The maximum width of the terminal window.
/// @param scrolling_text Pointer to the scrolling text buffer.
/// @param cdio_device_path Pointer to the CDIO device path string.
/// @param cdio_device_path_length Pointer to the length of the CDIO device path string.
/// @param cdio_device_speed Pointer to the CDIO device speed.
void sugar_curses_draw_header_sccdio
(
    SugarSi max_x,
    SugarChar* scrolling_text,
    const SugarChar *cdio_device_path,
    SugarSize *cdio_device_path_length,
    const SugarU16 *cdio_device_speed
);

/// @brief Draws the track list section for the SugarCubeCDIO TUI interface.
/// @param max_x The maximum width of the terminal window.
/// @param max_y The maximum height of the terminal window.
/// @param cdio_tracks Pointer to the CDIO tracks structure.
/// @param cdio_times Pointer to the CDIO times structure.

/// @param cdio_cdtext Pointer to the CDIO CD-Text structure.
/// @param longest_track_cdtext_length Pointer to the length of the longest track CD-Text.
/// @param tracks_to_list_on_current_page Pointer to the number of tracks to list on the current page.
/// @param list_track_offset Pointer to the track offset for listing.
/// @param selected_track Pointer to the currently selected track.
/// @param total_pages Pointer to the total number of pages.
/// @param selected_page Pointer to the currently selected page.
/// @param current_system_time_ms Pointer to the current system time in milliseconds.
void sugar_curses_draw_track_list_sccdio
(
    SugarSi max_x,
    SugarSi max_y,
    const SugarCDIOTracks *cdio_tracks,
    const SugarCDIOTimes *cdio_times,
    const SugarCDIOText *cdio_cdtext,
    SugarSize *longest_track_cdtext_length,
    SugarU8 *tracks_to_list_on_current_page,
    SugarU8 *list_track_offset,
    SugarU8 *selected_track,
    SugarU8 *total_pages,
    SugarU8 *selected_page,
    SugarU64 *current_system_time_ms
);

void sugar_curses_draw_information_sccdio
(
    SugarSi max_x,
    SugarSi max_y
);

/// @brief Draws the footer section for the SugarCubeCDIO TUI interface.
/// @param max_x The maximum width of the terminal window.
/// @param max_y The maximum height of the terminal window.
/// @param cdio_sectors Pointer to the CDIO sectors structure.
/// @param cdio_times Pointer to the CDIO times structure.
/// @param pulse_pactl Pointer to the Pulse Simple PActl structure.
/// @param active_track Pointer to the currently active track.
void sugar_curses_draw_footer_sccdio
(
    SugarSi max_x,
    SugarSi max_y,
    const SugarCDIOSectors *cdio_sectors,
    const SugarCDIOTimes *cdio_times,
    const SugarPulseSimplePActl *pulse_pactl,
    SugarU8 *active_track
);

/// SUGARCUBECDIO END ///

#endif /* SUGAR_CURSES_H */
