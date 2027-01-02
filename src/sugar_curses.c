// Blaz Bracko (ScriptoxD)
// 02.01.2027

////////////
// Libraries
////////////

#include <stdlib.h>
#include <inttypes.h>
#include <string.h>
#include <locale.h>
#include <ncurses.h>

#include "sugar_types.h"
#include "sugar_utils.h"
#include "sugar_cdio.h"
#include "sugar_pulse_simple.h"
#include "sugar_curses.h"

///////////////////////////////
// Private compiler definitions
///////////////////////////////

#define SUGAR_CURSES_ACCENT_COLOR "#C8AC69"

//////////////////
// Private helpers
//////////////////

SugarS16 PRIVATE_sugar_curses_convert_hex_color_to_curses_color_red(const SugarSChar* hex_color) {
    // Skip leading "#" sign if present
    if(hex_color[0] == '#') {
        hex_color++;
    }
    SugarS64 rgb = strtoul(hex_color, NULL, 16);
    SugarU8 red = (rgb >> 16) & 0xFF;
    return (SugarS16)((red * 1000 + 127) / 255);
}

SugarS16 PRIVATE_sugar_curses_convert_hex_color_to_curses_color_green(const SugarSChar* hex_color) {
    // Skip leading "#" sign if present
    if(hex_color[0] == '#') {
        hex_color++;
    }
    SugarS64 rgb = strtoul(hex_color, NULL, 16);
    SugarU8 green = (rgb >> 8) & 0xFF;
    return (SugarS16)((green * 1000 + 127) / 255);
}

SugarS16 PRIVATE_sugar_curses_convert_hex_color_to_curses_color_blue(const SugarSChar* hex_color) {
    // Skip leading "#" sign if present
    if(hex_color[0] == '#') {
        hex_color++;
    }
    SugarS64 rgb = strtoul(hex_color, NULL, 16);
    SugarU8 blue = rgb & 0xFF;
    return (SugarS16)((blue * 1000 + 127) / 255);
}

////////////////////////////////////
// Internal API: Lifetime management
////////////////////////////////////

SugarS8 INTERNAL_sugar_curses_create(void) {
    setlocale(LC_ALL, "");
    initscr();
    if(stdscr == NULL) {
        endwin();
        return -1;
    }
    if(cbreak() == ERR) {
        endwin();
        return -1;
    }
    if(noecho() == ERR) {
        endwin();
        return -1;
    }
    if(keypad(stdscr, TRUE) == ERR) {
        endwin();
        return -1;
    }
    if(nodelay(stdscr, TRUE) == ERR) {
        endwin();
        return -1;
    }
    if(curs_set(0) == ERR) {
        endwin();
        return -1;
    }
    if(has_colors() == true && can_change_color() == true && start_color() != ERR && COLORS > 8) {
        // init_color(COLOR_WHITE, 1000, 1000, 1000); // True white
        // init_color(COLOR_BLACK, 0, 0, 0);          // True black
        SugarS16 accent_red = PRIVATE_sugar_curses_convert_hex_color_to_curses_color_red(SUGAR_CURSES_ACCENT_COLOR);
        SugarS16 accent_green = PRIVATE_sugar_curses_convert_hex_color_to_curses_color_green(SUGAR_CURSES_ACCENT_COLOR);
        SugarS16 accent_blue = PRIVATE_sugar_curses_convert_hex_color_to_curses_color_blue(SUGAR_CURSES_ACCENT_COLOR);
        init_color(9, accent_red, accent_green, accent_blue); // Accent color
        init_pair(2, 9, COLOR_BLACK);
        init_pair(3, 9, COLOR_WHITE);
    } else if(COLORS == 8) {
        init_pair(2, COLOR_BLUE, COLOR_BLACK);
        init_pair(3, COLOR_BLUE, COLOR_WHITE);
    } else {
        init_pair(2, COLOR_WHITE, COLOR_BLACK);
        init_pair(3, COLOR_WHITE, COLOR_BLACK);
    }
    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    return 0;
}

SugarS8 INTERNAL_sugar_curses_kill(void) {
    if(endwin() == ERR) {
        return -1;
    }
    return 0;
}

///////////////////////////////
// Internal API: Input handling
///////////////////////////////

SugarS8 INTERNAL_sugar_curses_poll_input(void) {
    SugarSi input = getch();
    switch(input) {
        case '0':
            return SUGAR_CURSES_INPUT__KEY_0;
        case '1':
            return SUGAR_CURSES_INPUT__KEY_1;
        case '2':
            return SUGAR_CURSES_INPUT__KEY_2;
        case '9':
            return SUGAR_CURSES_INPUT__KEY_9;
        case 'q':
        case 'Q':
            return SUGAR_CURSES_INPUT__KEY_Q;
        case 'e':
        case 'E':
            return SUGAR_CURSES_INPUT__KEY_E;
        case 'r':
        case 'R':
            return SUGAR_CURSES_INPUT__KEY_R;
        case 'i':
        case 'I':
            return SUGAR_CURSES_INPUT__KEY_I;
        case 'p':
        case 'P':
            return SUGAR_CURSES_INPUT__KEY_P;
        case '\n':
            return SUGAR_CURSES_INPUT__KEY_ENTER;
        case ' ':
            return SUGAR_CURSES_INPUT__KEY_SPACE;
        case KEY_UP:
            return SUGAR_CURSES_INPUT__KEY_UP;
        case KEY_DOWN:
            return SUGAR_CURSES_INPUT__KEY_DOWN;
        case KEY_LEFT:
            return SUGAR_CURSES_INPUT__KEY_LEFT;
        case KEY_RIGHT:
            return SUGAR_CURSES_INPUT__KEY_RIGHT;
        case ERR:
            return -1;
        default:
            return -1;
    }
}

////////////////////////
// Internal API: Getters
////////////////////////

const SugarSChar* INTERNAL_sugar_curses_get_version(void) {
    return NCURSES_VERSION;
}

SugarCursesWindowSize INTERNAL_sugar_curses_get_window_size(void) {
    SugarCursesWindowSize size;
    getmaxyx(stdscr, size.height, size.width);
    return size;
}

//////////////////////////////////
// Internal API: Curses operations
//////////////////////////////////

void INTERNAL_sugar_curses_clear(void) {
    erase();
}

void INTERNAL_sugar_curses_refresh(void) {
    refresh();
}

// Yeah, I hate multi-line function definitions too, but here we are.
// I know, it's ugly, but it keeps the code readable and avoids horizontal scrolling.
// If you don't like it, send your complaints to <blaz.bracko@scriptoxd.net> and I'll happily ignore them.

/// SUGARCUBECDIO START ///

void INTERNAL_sugar_curses_draw_logo_SCCDIO
(
    SugarSi max_x,
    SugarSi max_y,
    SugarU8 is_exiting
) {
    attron(COLOR_PAIR(1));
    SugarSi start_x_logo = (max_x - 64) / 2;
    SugarSi start_y_logo = (max_y - 9) / 2;
    mvprintw(start_y_logo, start_x_logo, " (                                                (    (       )\n");
    start_y_logo++;
    mvprintw(start_y_logo, start_x_logo, " )\\ )                      (           )       (  )\\ ) )\\ ) ( /(\n");
    start_y_logo++;
    mvprintw(start_y_logo, start_x_logo, "(()/(  (  (  (     ) (     )\\    (  ( /(   (   )\\(()/((()/( )\\))\n");
    start_y_logo++;
    mvprintw(start_y_logo, start_x_logo, " /(_)))))\\ )\\))( ( /( )(  (((_)  ))\\ )\\()) ))(\\(((_)/(_))/(_)(_)\n");
    start_y_logo++;
    mvprintw(start_y_logo, start_x_logo, "(_)) /((_|(_))\\ )(_)|()\\  )\\___  /((_|(_)\\ /((_)\\__(_))_(_))((_)\n");
    start_y_logo++;
    mvprintw(start_y_logo, start_x_logo, "/ __(_))( (()(_|(_)_ ((_|(/ __(_))(| |(_|_))((/ __|   \\_ _|/ _ \\\n");
    start_y_logo++;
    mvprintw(start_y_logo, start_x_logo, "\\__ \\ || / _` |/ _` | '_|| (__| || | '_ Y -_)| (__| |) | || (_) |\n");
    start_y_logo++;
    mvprintw(start_y_logo, start_x_logo, "|___/\\_,_\\__, |\\__,_|_|   \\___|\\_,_|_.__|___| \\___|___/___|\\___/\n");
    start_y_logo++;
    if(is_exiting == 0) {
        mvprintw(start_y_logo, start_x_logo, "         |___/                                         Loading...\n\n");
    } else {
        mvprintw(start_y_logo, start_x_logo, "         |___/                                         Exiting...\n\n");
    }
    attroff(COLOR_PAIR(1));
}

void INTERNAL_sugar_curses_draw_header_SCCDIO
(
    SugarSi max_x,
    SugarSChar* scrolling_text,
    const SugarSChar *cdio_device_path,
    SugarSize *cdio_device_path_length,
    const SugarU16 *cdio_device_speed
) {
    attron(COLOR_PAIR(1));
    attron(A_REVERSE);
    SugarSi start_y_header = 0;
    mvhline(start_y_header, 0, ' ', max_x);
    mvhline(start_y_header + 1, 0, ' ', max_x);
    if(max_x >= 60) {
        mvprintw(start_y_header + 1, 1, "SugarCubeCDIO");
        if(*cdio_device_speed < 10) {
            mvprintw(start_y_header + 1, max_x - (SugarSi)*cdio_device_path_length - 6, "%s (x%" PRIu16 ")", cdio_device_path, *cdio_device_speed);
        } else {
            mvprintw(start_y_header + 1, max_x - (SugarSi)*cdio_device_path_length - 7, "%s (x%" PRIu16 ")", cdio_device_path, *cdio_device_speed);
        }
    } else {
        SugarSi start_x_text = (max_x - 13) / 2;
        mvprintw(start_y_header + 1, start_x_text, "SugarCubeCDIO");
    }
    mvhline(start_y_header + 2, 0, ' ', max_x);
    attroff(A_REVERSE);
    mvhline(start_y_header + 3, 0, ACS_HLINE, max_x);
    if(max_x >= 60) {
        mvprintw(start_y_header + 4, 1, "%s", scrolling_text);
    } else {
        SugarSi start_x_icon = (max_x - 5) / 2;
        mvprintw(start_y_header + 4, start_x_icon, "-||-");
    }
    mvaddch(start_y_header + 5, 0, ACS_HLINE);
    mvaddch(start_y_header + 5, 1, ACS_TTEE);
    mvhline(start_y_header + 5, 2, ACS_HLINE, max_x - 4);
    mvaddch(start_y_header + 5, max_x - 2, ACS_TTEE);
    mvaddch(start_y_header + 5, max_x - 1, ACS_HLINE);
    attroff(COLOR_PAIR(1));
}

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
) {
    SugarCDIOTracks *cdio_tracks = (SugarCDIOTracks *)cdio_tracks_struct;
    SugarCDIOTimes *cdio_times = (SugarCDIOTimes *)cdio_times_struct;
    SugarCDIOText *cdio_cdtext = (SugarCDIOText *)cdio_cdtext_struct;
    attron(COLOR_PAIR(1));
    SugarSi start_y_info = 6;
    SugarSi max_y_info = max_y - start_y_info - 5;
    mvaddch(start_y_info, 1, ACS_VLINE);
    mvaddch(start_y_info, max_x - 2, ACS_VLINE);
    mvaddch(start_y_info + 1, 1, ACS_LTEE);
    mvaddch(start_y_info + 1, max_x - 2, ACS_RTEE);
    mvvline(start_y_info + 2, 1, ACS_VLINE, max_y_info - 5);
    mvvline(start_y_info + 2, max_x - 2, ACS_VLINE, max_y_info - 5);
    mvaddch(start_y_info + max_y_info - 3, 1, ACS_LTEE);
    mvaddch(start_y_info + max_y_info - 3, max_x - 2, ACS_RTEE);
    mvaddch(start_y_info + max_y_info - 2, 1, ACS_VLINE);
    mvaddch(start_y_info + max_y_info - 2, max_x - 2, ACS_VLINE);
    SugarSChar release_info[256];
    snprintf(release_info, sizeof(release_info), "%s - %s (%02" PRIu8 " / %02" PRIu8 ")", cdio_cdtext->release_artist, cdio_cdtext->release_title, *cdio_tracks->active, *cdio_tracks->total);
    SugarSi release_info_length = (SugarSi)strlen(release_info);
    SugarSi start_x_release_info = (max_x - release_info_length) / 2;
    if(max_x - 6 > release_info_length || max_x >= 60) {
        mvprintw(start_y_info, start_x_release_info, "%s", release_info);
    } else {
        start_x_release_info = (max_x - 7) / 2;
        mvprintw(start_y_info, start_x_release_info, "%02" PRIu8 " / %02" PRIu8, *cdio_tracks->active, *cdio_tracks->total);
    }
    mvhline(start_y_info + 1, 2, ACS_HLINE, max_x - 4);
    if(max_y < 26) {

    } else {
        SugarSi track_info_start_y = ((max_y_info / 2) - 5);
        if((SugarSize)max_x > *longest_track_cdtext_length + 33) {
            SugarU8 top_line_drawn = 0;
            SugarU8 bottom_line_drawn = 0;
            for(SugarU8 i = 0; i < *tracks_to_list_on_current_page; i++) {
                SugarU8 track_index = i + *list_track_offset;
                SugarSChar track_info[256];
                SugarSChar track_total_time_mmss[6];
                INTERNAL_sugar_utils_ms_to_mmss(*cdio_times->tracks_total[track_index], track_total_time_mmss, sizeof(track_total_time_mmss));
                INTERNAL_sugar_utils_format_track_list_item_SCCDIO(*longest_track_cdtext_length + 24, track_index + 1, track_total_time_mmss, cdio_cdtext->tracks_titles[track_index], cdio_cdtext->tracks_artists[track_index], track_info, sizeof(track_info));
                SugarSi track_info_length = (SugarSi)strlen(track_info);
                SugarSi track_info_x = (max_x - track_info_length) / 2;
                if(!top_line_drawn) {
                    mvhline(start_y_info + track_info_start_y - 1, track_info_x, ACS_HLINE, track_info_length);
                    top_line_drawn = 1;
                }
                if(track_index == *cdio_tracks->active - 1) {
                    if(*selected_track - 1 == track_index) {
                        attroff(COLOR_PAIR(1));
                        attron(COLOR_PAIR(2));
                        attron(A_BOLD);
                        mvprintw(start_y_info + track_info_start_y + i, track_info_x - 2, "→");
                        attroff(A_BOLD);
                        attron(A_REVERSE);
                        //attroff(COLOR_PAIR(2));
                        //attron(COLOR_PAIR(3));
                        mvprintw(start_y_info + track_info_start_y + i, track_info_x, "%s", track_info);
                        //attroff(COLOR_PAIR(3));
                        //attron(COLOR_PAIR(2));
                        attroff(A_REVERSE);
                        attron(A_BOLD);
                        mvprintw(start_y_info + track_info_start_y + i, track_info_x + track_info_length + 1, "←");
                        attroff(A_BOLD);
                        attroff(COLOR_PAIR(2));
                        attron(COLOR_PAIR(1));
                    } else {
                        attron(A_REVERSE);
                        attroff(COLOR_PAIR(1));
                        attron(COLOR_PAIR(2));
                        mvprintw(start_y_info + track_info_start_y + i, track_info_x, "%s", track_info);
                        attroff(COLOR_PAIR(2));
                        attron(COLOR_PAIR(1));
                        attroff(A_REVERSE);
                    }
                } else {
                    if(*selected_track - 1 == track_index) {
                        attron(A_BOLD);
                        attroff(COLOR_PAIR(1));
                        attron(COLOR_PAIR(2));
                        mvprintw(start_y_info + track_info_start_y + i, track_info_x - 2, "→");
                        mvprintw(start_y_info + track_info_start_y + i, track_info_x, "%s", track_info);
                        mvprintw(start_y_info + track_info_start_y + i, track_info_x + track_info_length + 1, "←");
                        attroff(COLOR_PAIR(2));
                        attron(COLOR_PAIR(1));
                        attroff(A_BOLD);
                    } else {
                        mvprintw(start_y_info + track_info_start_y + i, track_info_x, "%s", track_info);
                    }
                }
                if(!bottom_line_drawn) {
                    SugarU8 empty_lines = 10 - *tracks_to_list_on_current_page;
                    mvhline(start_y_info + track_info_start_y + *tracks_to_list_on_current_page + empty_lines, track_info_x, ACS_HLINE, track_info_length);
                    bottom_line_drawn = 1;
                }
            }
        } else {
            SugarSi track_info_x = (max_x - 8) / 2;
            SugarU8 top_line_drawn = 0;
            SugarU8 bottom_line_drawn = 0;
            for(SugarU8 i = 0; i < *tracks_to_list_on_current_page; i++) {
                if(!top_line_drawn) {
                    mvhline(start_y_info + track_info_start_y - 1, track_info_x, ACS_HLINE, 8);
                    top_line_drawn = 1;
                }
                if(i == *cdio_tracks->active - 1) {
                    attron(A_REVERSE);
                    mvprintw(start_y_info + track_info_start_y + i, track_info_x, "Track %02" PRIu8, i + 1);
                    attroff(A_REVERSE);
                } else {
                    mvprintw(start_y_info + track_info_start_y + i, track_info_x, "Track %02" PRIu8, i + 1);
                }
                if(!bottom_line_drawn) {
                    SugarU8 empty_lines = 10 - *tracks_to_list_on_current_page;
                    mvhline(start_y_info + track_info_start_y + *tracks_to_list_on_current_page + empty_lines, track_info_x, ACS_HLINE, 8);
                    bottom_line_drawn = 1;
                }
            }
        }
    }
    mvhline(start_y_info + max_y_info - 3, 2, ACS_HLINE, max_x - 4);
    SugarSChar progress_current_mmss[6];
    if(max_x >= 60) {
        INTERNAL_sugar_utils_ms_to_mmss(*cdio_times->track_current, progress_current_mmss, sizeof(progress_current_mmss));
        SugarSChar current_system_time_hhmmss[9];
        INTERNAL_sugar_utils_ms_to_hhmmss(*current_system_time_ms, current_system_time_hhmmss, sizeof(current_system_time_hhmmss));
        mvprintw(start_y_info + max_y_info - 2, 3, "[T] Page %02" PRIu8 " of %02" PRIu8, *selected_page, *total_pages);
        mvprintw(start_y_info + max_y_info - 2, max_x - 11, "%s", current_system_time_hhmmss);
    } else {
        SugarSi page_x = (max_x - 17) / 2;
        mvprintw(start_y_info + max_y_info - 2, page_x, "[T] Page %02" PRIu8 " of %02" PRIu8, *selected_page, *total_pages);
    }
    attroff(COLOR_PAIR(1));
}

void INTERNAL_sugar_curses_draw_information_SCCDIO
(
    SugarSi max_x,
    SugarSi max_y
) {
    SugarSi start_y_info = 6;
    SugarSi max_y_info = max_y - start_y_info - 5;
    mvaddch(start_y_info, 1, ACS_VLINE);
    mvaddch(start_y_info, max_x - 2, ACS_VLINE);
    mvaddch(start_y_info + 1, 1, ACS_LTEE);
    mvaddch(start_y_info + 1, max_x - 2, ACS_RTEE);
    mvvline(start_y_info + 2, 1, ACS_VLINE, max_y_info - 5);
    mvvline(start_y_info + 2, max_x - 2, ACS_VLINE, max_y_info - 5);
    mvaddch(start_y_info + max_y_info - 3, 1, ACS_LTEE);
    mvaddch(start_y_info + max_y_info - 3, max_x - 2, ACS_RTEE);
    mvaddch(start_y_info + max_y_info - 2, 1, ACS_VLINE);
    mvaddch(start_y_info + max_y_info - 2, max_x - 2, ACS_VLINE);
    SugarSi start_x_information_info = (max_x - 11) / 2;
    mvprintw(start_y_info, start_x_information_info, "%s", "Information");
}

void INTERNAL_sugar_curses_draw_footer_SCCDIO
(
    SugarSi max_x,
    SugarSi max_y,
    const void *cdio_sectors_struct,
    const void *cdio_times_struct,
    const void *pulse_pactl_struct,
    SugarU8 *active_track
) {
    SugarCDIOSectors *cdio_sectors = (SugarCDIOSectors *)cdio_sectors_struct;
    SugarCDIOTimes *cdio_times = (SugarCDIOTimes *)cdio_times_struct;
    SugarPulseSimplePActl *pulse_pactl = (SugarPulseSimplePActl *)pulse_pactl_struct;
    attron(COLOR_PAIR(1));
    SugarSi start_y_progress = max_y - 3;
    mvaddch(start_y_progress - 3, 0, ACS_HLINE);
    mvaddch(start_y_progress - 3, 1, ACS_BTEE);
    mvhline(start_y_progress - 3, 2, ACS_HLINE, max_x - 2);
    mvaddch(start_y_progress - 3, max_x - 2, ACS_BTEE);
    mvaddch(start_y_progress - 3, max_x, ACS_TTEE);
    mvhline(start_y_progress - 1, 0, ACS_HLINE, max_x);
    attron(A_REVERSE);
    mvhline(start_y_progress, 0, ' ', max_x);
    mvhline(start_y_progress + 1, 0, ' ', max_x);
    mvhline(start_y_progress + 2, 0, ' ', max_x);
    mvhline(start_y_progress + 1, 1, ACS_VLINE, 1);
    mvhline(start_y_progress + 1, max_x - 23, ACS_VLINE, 1);
    mvhline(start_y_progress + 1, max_x - 2, ACS_VLINE, 1);
    SugarSi bar_width = max_x - 24;
    SugarSi filled_width = ((SugarSi)(*cdio_times->progress_percent * bar_width)) / 100;
    attroff(COLOR_PAIR(1));
    for(SugarSi i = 0; i < filled_width; i++) {
        attron(COLOR_PAIR(2));
        mvaddch(start_y_progress + 1, i + 2, ' ');
        attroff(COLOR_PAIR(2));
    }
    bar_width = 20;
    filled_width = ((SugarSi)*pulse_pactl->volume_percent * bar_width) / 100;
    for(SugarSi i = 0; i < filled_width; i++) {
        attron(COLOR_PAIR(2));
        mvaddch(start_y_progress + 1, max_x - 22 + i, ' ');
        attroff(COLOR_PAIR(2));
    }
    attron(COLOR_PAIR(1));
    attroff(A_REVERSE);
    SugarSChar progress_current_mmss[6];
    SugarSChar progress_total_mmss[6];
    INTERNAL_sugar_utils_ms_to_mmss(*cdio_times->track_current, progress_current_mmss, sizeof(progress_current_mmss));
    INTERNAL_sugar_utils_ms_to_mmss(*cdio_times->tracks_total[*active_track - 1], progress_total_mmss, sizeof(progress_total_mmss));
    if(max_x >= 60) {
        mvprintw(start_y_progress - 2, 1, "%" PRId32 " / %" PRId32 " (%" PRId32 " / %" PRId32 ")", *cdio_sectors->track_current, *cdio_sectors->track_total, *cdio_sectors->cd_current, *cdio_sectors->cd_total);
        SugarSChar time_volume_info[64];
        snprintf(time_volume_info, sizeof(time_volume_info), "%s / %s (%" PRIu8 "%%) %" PRIu8 "%%", progress_current_mmss, progress_total_mmss, *cdio_times->progress_percent, *pulse_pactl->volume_percent);
        mvprintw(start_y_progress - 2, max_x - (SugarSi)strlen(time_volume_info) - 1, "%s", time_volume_info);
    } else {
        mvprintw(start_y_progress - 2, 1, "%" PRId32 " / %" PRId32, *cdio_sectors->track_current, *cdio_sectors->track_total);
        mvprintw(start_y_progress - 2, max_x - 14, "%s / %s", progress_current_mmss, progress_total_mmss);
    }
    attroff(COLOR_PAIR(1));
}

/// SUGARCUBECDIO END ///
