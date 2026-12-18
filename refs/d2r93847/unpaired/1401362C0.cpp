// Source/D2Client/Game/Roster.cpp
// Roster entry getter: the pointer at +0x40, with D2R's verification of the entry. Written from the disassembly.
#include "D2Assert.h"

struct sub_00000001401362C0_Entry
{
    char _unk0x00[0x40];
    void* pData;                                     // +0x40
};

// 0x00000001401362C0
void* sub_00000001401362C0(sub_00000001401362C0_Entry* pEntry)
{
#line 637 "D2Client\\src\\Game\\Roster.cpp"
    D2_VERIFY(pEntry, nullptr);
    return pEntry->pData;
}
