// Blaz Bracko (ScriptoxD)
// 23.12.2026

////////////
// Libraries
////////////

#include "sugar_types.h"
#include "sugar_cube.h"

///////////////////////////////
// Private compiler definitions
///////////////////////////////

/// @brief The version of the SugarCube shared library.
#define SUGAR_SUGARCUBE_VERSION "2.1.1"

///////////////
// API: Getters
///////////////

const SugarChar* sugar_cube_get_version() {
    return SUGAR_SUGARCUBE_VERSION;
}
