// Blaz Bracko (ScriptoxD)
// 02.01.2027

#ifndef SUGAR_THREADS_H
#define SUGAR_THREADS_H

////////////////////////////
// Internal type definitions
////////////////////////////

typedef struct SugarThreadContext SugarThreadContext;

///////////////////////////////////
// Internal API: Context management
///////////////////////////////////

SugarThreadContext *INTERNAL_sugar_threads_create_context(void);
void* INTERNAL_sugar_threads_kill_context(void* arg);

////////////////////////
// Internal API: Getters
////////////////////////

SugarU8* INTERNAL_sugar_threads_get_error(SugarThreadContext *thread_ctx);

////////////////////////
// Internal API: Setters
////////////////////////

SugarS8 INTERNAL_sugar_threads_set_running(SugarThreadContext *thread_ctx, SugarU8 running);

//////////////////////////////////
// Internal API: Thread operations
//////////////////////////////////

/// SUGARCUBECDIO START ///

void* INTERNAL_sugar_threads_populate_context_SCCDIO(void* arg);
void* INTERNAL_sugar_threads_curses_loading_exiting_loop_SCCDIO(void* arg);
void* INTERNAL_sugar_threads_curses_main_loop_SCCDIO(void* arg);
void* INTERNAL_sugar_threads_cdio_main_loop_SCCDIO(void* arg);

/// SUGARCUBECDIO END ///

#endif /* SUGAR_THREADS_H */
