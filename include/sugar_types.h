// Blaz Bracko (ScriptoxD)
// 02.01.2027

#ifndef SUGAR_TYPES_H
#define SUGAR_TYPES_H

////////////
// Libraries
////////////

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

////////////////////////////////////
// Public signed integer definitions
////////////////////////////////////

/// @brief Signed integer type.
/// @note The exact size of this type may vary depending on the platform, only 16 bits (2 bytes) are guaranteed.
typedef int SugarSi;

/// @brief Signed 8-bit integer type.
typedef int8_t SugarS8;

/// @brief Signed 16-bit integer type.
typedef int16_t SugarS16;

/// @brief Signed 32-bit integer type.
typedef int32_t SugarS32;

/// @brief Signed 64-bit integer type.
typedef int64_t SugarS64;

#ifdef __SIZEOF_INT128__
/// @brief Signed 128-bit integer type.
/// @note Non-standard extension; available only on 64-bit GCC/Clang targets.
__extension__ typedef __int128 SugarS128;
#endif

//////////////////////////////////////
// Public unsigned integer definitions
//////////////////////////////////////

/// @brief Unsigned integer type.
/// @note The exact size of this type may vary depending on the platform, only 16 bits (2 bytes) are guaranteed.
typedef unsigned int SugarUi;

/// @brief Unsigned 8-bit integer type.
typedef uint8_t SugarU8;

/// @brief Unsigned 16-bit integer type.
typedef uint16_t SugarU16;

/// @brief Unsigned 32-bit integer type.
typedef uint32_t SugarU32;

/// @brief Unsigned 64-bit integer type.
typedef uint64_t SugarU64;

#ifdef __SIZEOF_INT128__
/// @brief Unsigned 128-bit integer type.
/// @note Non-standard extension; available only on 64-bit GCC/Clang targets.
__extension__ typedef unsigned __int128 SugarU128;
#endif

////////////////////////////////////
// Public floating point definitions
////////////////////////////////////

/// @brief 32-bit floating point type.
typedef float SugarF32;

/// @brief 64-bit floating point type.
typedef double SugarF64;

/// @brief Extended-precision floating point type.
/// @note Size and precision vary by platform (commonly 64-bit, 80-bit padded to 16 bytes, or 128-bit).
typedef long double SugarExF;

/////////////////////////////
// Public boolean definitions
/////////////////////////////

/// @brief Boolean type.
typedef bool SugarBool;

///////////////////////////////
// Public character definitions
///////////////////////////////

/// @brief Signed 8-bit character type.
typedef char SugarSChar;

/// @brief Unsigned 8-bit character type.
typedef unsigned char SugarUChar;

//////////////////////////
// Public size definitions
//////////////////////////

/// @brief Size type.
/// @note The exact size of this type may vary depending on the platform, only 16 bits (2 bytes) are guaranteed.
typedef size_t SugarSize;

#endif /* SUGAR_TYPES_H */
