// Blaz Bracko (ScriptoxD)
// 02.01.2027

////////////
// Libraries
////////////

#include <stdio.h>
#include <pthread.h>

#include "sugar_types.h"
#include "sugar_curses.h"
#include "sugar_threads.h"
#include "sugar_main.h"

///////////////////////////
// Private type definitions
///////////////////////////

typedef pthread_t SugarThread;

////////////////////////////////
// Public API: Binary operations
////////////////////////////////

/// SUGARCUBECDIO START ///

SugarSi PUBLIC_sugar_main_start_SCCDIO(void) {
    printf("\033]2;SugarCubeCDIO\007");
    INTERNAL_sugar_curses_create();
    SugarThreadContext *thread_ctx = INTERNAL_sugar_threads_create_context();
    if(thread_ctx == NULL) {
        return 1;
    }
    SugarThread shared_context_thread;
    SugarThread curses_thread;
    SugarThread cdio_thread;
    SugarU8 *error;
    if(pthread_create(&shared_context_thread, NULL, INTERNAL_sugar_threads_populate_context_SCCDIO, thread_ctx) != 0) {
        return 1;
    }
    if(pthread_create(&curses_thread, NULL, INTERNAL_sugar_threads_curses_loading_exiting_loop_SCCDIO, thread_ctx) != 0) {
        return 1;
    }
    pthread_join(shared_context_thread, NULL);
    pthread_join(curses_thread, NULL);
    error = INTERNAL_sugar_threads_get_error(thread_ctx);
    if(*error != 0) {
        return 1;
    }
    INTERNAL_sugar_threads_set_running(thread_ctx, 1);
    if(pthread_create(&curses_thread, NULL, INTERNAL_sugar_threads_curses_main_loop_SCCDIO, thread_ctx) != 0) {
        return 1;
    }
    if(pthread_create(&cdio_thread, NULL, INTERNAL_sugar_threads_cdio_main_loop_SCCDIO, thread_ctx) != 0) {
        return 1;
    }
    pthread_join(curses_thread, NULL);
    pthread_join(cdio_thread, NULL);
    error = INTERNAL_sugar_threads_get_error(thread_ctx);
    if(*error != 0) {
        return 1;
    }
    INTERNAL_sugar_threads_set_running(thread_ctx, 1);
    if(pthread_create(&curses_thread, NULL, INTERNAL_sugar_threads_curses_loading_exiting_loop_SCCDIO, thread_ctx) != 0) {
        return 1;
    }
    if(pthread_create(&shared_context_thread, NULL, INTERNAL_sugar_threads_kill_context, thread_ctx) != 0) {
        return 1;
    }
    pthread_join(curses_thread, NULL);
    pthread_join(shared_context_thread, NULL);
    thread_ctx = NULL;
    INTERNAL_sugar_curses_kill();
    return 0;
}

/// SUGARCUBECDIO END ///
