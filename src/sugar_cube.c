// Blaz Bracko (ScriptoxD)
// 02.01.2027

////////////
// Libraries
////////////

#include "sugar_types.h"
#include "sugar_cube.h"

///////////////////////////////
// Private compiler definitions
///////////////////////////////

#define SUGAR_SUGARCUBE_VERSION "1.0.0"

////////////////////////
// Internal API: Getters
////////////////////////

const SugarSChar* INTERNAL_sugar_cube_get_version(void) {
    return SUGAR_SUGARCUBE_VERSION;
}
