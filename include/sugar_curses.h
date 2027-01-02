// Blaz Bracko (ScriptoxD)
// 02.01.2027

#ifndef SUGAR_CURSES_H
#define SUGAR_CURSES_H

////////////////////////////////
// Internal compiler definitions
////////////////////////////////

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

////////////////////////////
// Internal type definitions
////////////////////////////

typedef struct SugarCursesWindowSize {
    SugarSi width;
    SugarSi height;
} SugarCursesWindowSize;

////////////////////////////////////
// Internal API: Lifetime management
////////////////////////////////////

SugarS8 INTERNAL_sugar_curses_create(void);
SugarS8 INTERNAL_sugar_curses_kill(void);

///////////////////////////////
// Internal API: Input handling
///////////////////////////////

SugarS8 INTERNAL_sugar_curses_poll_input(void);

////////////////////////
// Internal API: Getters
////////////////////////

const SugarSChar* INTERNAL_sugar_curses_get_version(void);
SugarCursesWindowSize INTERNAL_sugar_curses_get_window_size(void);

//////////////////////////////////
// Internal API: Curses operations
//////////////////////////////////

void INTERNAL_sugar_curses_clear(void);
void INTERNAL_sugar_curses_refresh(void);

// Yeah, I hate multi-line function definitions too, but here we are.
// I know, it's ugly, but it keeps the code readable and avoids horizontal scrolling.
// If you don't like it, send your complaints to <blaz.bracko@scriptoxd.net> and I'll happily ignore them.

/// SUGARCUBECDIO START ///

void INTERNAL_sugar_curses_draw_logo_SCCDIO
(
    SugarSi max_x,
    SugarSi max_y,
    SugarU8 exiting
);
void INTERNAL_sugar_curses_draw_header_SCCDIO
(
    SugarSi max_x,
    SugarSChar* scrolling_text,
    const SugarSChar *cdio_device_path,
    SugarSize *cdio_device_path_length,
    const SugarU16 *cdio_device_speed
);
void INTERNAL_sugar_curses_draw_track_list_SCCDIO
(
    SugarSi max_x,
    SugarSi max_y,
    const void *cdio_tracks_struct,
    const void *cdio_times_struct,
    const void *cdio_cdtext_struct,
    SugarSize *longest_track_cdtext_length,
    SugarU8 *tracks_to_list_on_current_page,
    SugarU8 *list_track_offset,
    SugarU8 *selected_track,
    SugarU8 *total_pages,
    SugarU8 *selected_page,
    SugarU64 *current_system_time_ms
);
void INTERNAL_sugar_curses_draw_information_SCCDIO
(
    SugarSi max_x,
    SugarSi max_y
);
void INTERNAL_sugar_curses_draw_footer_SCCDIO
(
    SugarSi max_x,
    SugarSi max_y,
    const void *cdio_sectors_struct,
    const void *cdio_times_struct,
    const void *pulse_pactl_struct,
    SugarU8 *active_track
);

/// SUGARCUBECDIO END ///

#endif /* SUGAR_CURSES_H */
