#pragma once

#include <math.h>
#include <stdint.h>
#include <string.h>

// How a mapping's value is laid out in Modbus registers ("type" in matter_structure).
enum class RegisterFormat : uint8_t {
    Raw16,     // default: one 16-bit register, scaled by the Matter device wrapper
    Float32LE, // "float32le": IEEE-754 over two registers, low word first (e.g. Shelly)
    Float32BE, // "float32be": IEEE-754 over two registers, high word first
};

inline RegisterFormat register_format_from_string(const char *type)
{
    if (type && strcmp(type, "float32le") == 0) return RegisterFormat::Float32LE;
    if (type && strcmp(type, "float32be") == 0) return RegisterFormat::Float32BE;
    return RegisterFormat::Raw16;
}

// Decode a float in V / A / W into Matter milli-units. `first` is the register at
// the lower address. Returns false for values that aren't a usable measurement.
inline bool decode_float32_milli(RegisterFormat format, uint16_t first, uint16_t second, int64_t &out)
{
    const bool low_first = format == RegisterFormat::Float32LE;
    const uint32_t bits = low_first ? ((uint32_t)second << 16) | first
                                    : ((uint32_t)first << 16) | second;
    float f;
    memcpy(&f, &bits, sizeof(f));
    if (!isfinite(f) || fabsf(f) > 1e12f) return false;
    out = llround((double)f * 1000.0);
    return true;
}
