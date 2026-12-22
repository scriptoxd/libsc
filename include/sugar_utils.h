// Blaz Bracko (ScriptoxD)
// 22.12.2026

#ifndef SUGAR_UTILS_H
#define SUGAR_UTILS_H

//////////////////////////////
// Public compiler definitions
//////////////////////////////

/// @brief The left half of SugarCubeCDIO's scrolling text (stitched to the left of the current track information).
#define SUGAR_SCROLLING_TEXT_CDIO__LEFT "   Welcome to SugarCubeCDIO!   -   No algorithms, no ads, just pure laser-guided nostalgia and physical media supremacy.   -   You actually own this music! Can you believe that? Take that, streaming!   -   You can control SugarCubeCDIO with your keyboard!   -   'Q' to quit, 'P' or 'SPACE' to play/pause, 'R' to restart track, 'I' to toggle between track list and information page, 'UP ARROW' to select previous track, 'DOWN ARROW' to select next track, 'ENTER' to play selected track, 'LEFT ARROW' to seek backwards by 3 seconds, 'RIGHT ARROW' to seek forwards by 3 seconds, '1' to display previous track list page, '2' to display next track list page, '9' to decrease volume by 5 percent, '0' to increase volume by 5 percent.   -   Now playing:"
/// @brief The right half of SugarCubeCDIO's scrolling text (stitched to the right of the current track information).
#define SUGAR_SCROLLING_TEXT_CDIO__RIGHT  "   -   Long live the CD!   -   Made with love by Blaz Bracko (ScriptoxD).   -"

///////////////////////
// API: Time operations
///////////////////////

/// @brief Gets the local system time in milliseconds since midnight.
/// @return The number of milliseconds since midnight.
SugarU64 sugar_utils_get_local_ms_since_midnight();

/// @brief Converts milliseconds to a "MM:SS" formatted string.
/// @param ms The number of milliseconds.
/// @param buffer The buffer to store the formatted string.
/// @param buffer_size The size of the buffer.
void sugar_utils_ms_to_mmss(SugarU64 ms, SugarChar *buffer, SugarSize buffer_size);

/// @brief Converts milliseconds to a "HH:MM:SS" formatted string.
/// @param ms The number of milliseconds.
/// @param buffer The buffer to store the formatted string.
/// @param buffer_size The size of the buffer.
void sugar_utils_ms_to_hhmmss(SugarU64 ms, SugarChar *buffer, SugarSize buffer_size);

/////////////////////////////////
// API: Scrolling text operations
/////////////////////////////////

/// @brief Cuts the scrolling text from the front starting at the specified index.
/// @param input_buffer The input buffer containing the scrolling text.
/// @param output_buffer The output buffer to store the resulting text.
/// @param output_buffer_size The size of the output buffer.
/// @param max_length The maximum length of the output text.
/// @param start_index The starting index from which to cut the text.
void sugar_utils_cut_scrolling_text_front(const SugarChar *input_buffer, SugarChar *output_buffer, SugarSize output_buffer_size, SugarSize max_length, SugarSi start_index);

/// @brief Cuts the scrolling text from the back, keeping only the last part up to the specified maximum length.
/// @param input_buffer The input buffer containing the scrolling text.
/// @param output_buffer The output buffer to store the resulting text.
/// @param output_buffer_size The size of the output buffer.
/// @param max_length The maximum length of the output text.
void sugar_utils_cut_scrolling_text_back(const SugarChar *input_buffer, SugarChar *output_buffer, SugarSize output_buffer_size, SugarSize max_length);

/////////////////////////////
// API: Track list operations
/////////////////////////////

/// @brief Formats a track list item for display. Used specifically for SugarCubeCDIO.
/// @param width Width of the display area.
/// @param track Track number.
/// @param track_length_mmss Track length in MM:SS format.
/// @param track_artist Track artist.
/// @param track_title Track title.
/// @param buffer Buffer to store the formatted string.
/// @param buffer_size Size of the buffer.
void sugar_utils_format_track_list_item_sccdio(SugarSize width, SugarU8 track, const SugarChar *track_length_mmss, const SugarChar *track_artist, const SugarChar *track_title, SugarChar *buffer, SugarSize buffer_size);

#endif /* SUGAR_UTILS_H */
