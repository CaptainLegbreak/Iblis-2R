// Source/D2Common/Dungeon/Dungeon.cpp
// Bit 0 of the room's flags at +0x54, with D2R's verification of the room (it does not return). Written from the disassembly.
#include "D2Assert.h"

struct sub_00000001402F0600_Room
{
    char _unk0x00[0x54];
    unsigned int dwFlags;                            // +0x54
};

// 0x00000001402F0600
unsigned int sub_00000001402F0600(sub_00000001402F0600_Room* pRoom)
{
    if (!pRoom)
    {
        if ([](...) -> bool {
#line 1088 "D2Common\\src\\Dungeon\\Dungeon.cpp"
            static D2AssertSite site = { __FILE__, __LINE__, "", "Verification Failed" };
            return D2_ReportAssert(&site); }())
            __debugbreak();
    }

    return pRoom->dwFlags & 1;
}
