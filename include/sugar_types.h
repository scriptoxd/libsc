// Blaz Bracko (ScriptoxD)
// 22.12.2026

#ifndef SUGAR_TYPES_H
#define SUGAR_TYPES_H

////////////
// Libraries
////////////

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

//////////////////////
// Integer definitions
//////////////////////

/// @brief Signed integer type.
typedef int SugarSi;
/// @brief Signed 8-bit integer type.
typedef int8_t SugarS8;
/// @brief Signed 16-bit integer type.
typedef int16_t SugarS16;
/// @brief Signed 32-bit integer type.
typedef int32_t SugarS32;
/// @brief Signed 64-bit integer type.
typedef int64_t SugarS64;
/// @brief Unsigned integer type.
typedef unsigned int SugarUi;
/// @brief Unsigned 8-bit integer type.
typedef uint8_t SugarU8;
/// @brief Unsigned 16-bit integer type.
typedef uint16_t SugarU16;
/// @brief Unsigned 32-bit integer type.
typedef uint32_t SugarU32;
/// @brief Unsigned 64-bit integer type.
typedef uint64_t SugarU64;

/////////////////////////////
// Floating point definitions
/////////////////////////////

/// @brief 32-bit floating point type.
typedef float SugarF32;
/// @brief 64-bit floating point type.
typedef double SugarF64;

//////////////////////
// Boolean definitions
//////////////////////

/// @brief Boolean type.
typedef bool SugarBool;

////////////////////////
// Character definitions
////////////////////////

/// @brief Signed character type.
typedef char SugarChar;
/// @brief Unsigned character type.
typedef unsigned char SugarUChar;

///////////////////
// Size definitions
///////////////////

/// @brief Size type - This is different across platforms.
typedef size_t SugarSize;

#endif /* SUGAR_TYPES_H */
