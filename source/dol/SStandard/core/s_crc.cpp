#include <game/SStandard/core/s_crc.hpp>
#include <revolution/OS.h>

u32 sCrc::calcCRC32(const void *data, u32 size) {
    return OSCalcCRC32(data, size);
}
