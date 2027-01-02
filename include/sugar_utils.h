// Blaz Bracko (ScriptoxD)
// 02.01.2027

#ifndef SUGAR_UTILS_H
#define SUGAR_UTILS_H

////////////////////////////////
// Internal compiler definitions
////////////////////////////////

/// SUGARCUBECDIO START ///

#define SUGAR_SCROLLING_TEXT_CDIO__LEFT "   Welcome to SugarCubeCDIO!   -   No algorithms, no ads, just pure laser-guided nostalgia and physical media supremacy.   -   You actually own this music! Can you believe that? Take that, streaming!   -   You can control SugarCubeCDIO with your keyboard!   -   'Q' to quit, 'P' or 'SPACE' to play/pause, 'R' to restart track, 'I' to toggle between track list and information page, 'UP ARROW' to select previous track, 'DOWN ARROW' to select next track, 'ENTER' to play selected track, 'LEFT ARROW' to seek backwards by 3 seconds, 'RIGHT ARROW' to seek forwards by 3 seconds, '1' to display previous track list page, '2' to display next track list page, '9' to decrease volume by 5 percent, '0' to increase volume by 5 percent.   -   Now playing:"
#define SUGAR_SCROLLING_TEXT_CDIO__RIGHT  "   -   Long live the CD!   -   Made with love by Blaz Bracko (ScriptoxD).   -"

/// SUGARCUBECDIO END ///

////////////////////////////////
// Internal API: Time operations
////////////////////////////////

SugarU64 INTERNAL_sugar_utils_get_local_ms_since_midnight();
void INTERNAL_sugar_utils_ms_to_mmss(SugarU64 ms, SugarSChar *buffer, SugarSize buffer_size);
void INTERNAL_sugar_utils_ms_to_hhmmss(SugarU64 ms, SugarSChar *buffer, SugarSize buffer_size);

//////////////////////////////////////////
// Internal API: Scrolling text operations
//////////////////////////////////////////

void INTERNAL_sugar_utils_cut_scrolling_text_front(const SugarSChar *input_buffer, SugarSChar *output_buffer, SugarSize output_buffer_size, SugarSize max_length, SugarSi start_index);
void INTERNAL_sugar_utils_cut_scrolling_text_back(const SugarSChar *input_buffer, SugarSChar *output_buffer, SugarSize output_buffer_size, SugarSize max_length);

//////////////////////////////////////
// Internal API: Track list operations
//////////////////////////////////////

/// SUGARCUBECDIO START ///

void INTERNAL_sugar_utils_format_track_list_item_SCCDIO(SugarSize width, SugarU8 track, const SugarSChar *track_length_mmss, const SugarSChar *track_artist, const SugarSChar *track_title, SugarSChar *buffer, SugarSize buffer_size);

/// SUGARCUBECDIO END ///

#endif /* SUGAR_UTILS_H */
