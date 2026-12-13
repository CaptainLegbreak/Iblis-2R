#include "D2Assert.h"

struct Data_140435570
{
    char unk0x00[0x36];
    unsigned char nFlags;                   // 0x36
    bool HasFlag(int nFlag) const { return (nFlags >> nFlag) & 1; }
};

struct Unit_140435570
{
    Data_140435570* pData;                  // 0x00
};

struct State_140435570
{
    char unk0x00[0x11];
    char bEnabled;                          // 0x11
    char unk0x12[0x14 - 0x12];
    char nMode;                             // 0x14
    char unk0x15[0x3C - 0x15];
    char bBlocked;                          // 0x3C
};

// True for id 0xF6 when the unit's data has neither flag 1 nor 2 set and the state is enabled, in mode 1 and not blocked.
// 0x0000000140435570
bool sub_0000000140435570(State_140435570* pState, short nId, void* pUnused, Unit_140435570* pUnit)
{
    if (nId == 0xF6)
    {
        D2_ASSERT(pUnit);
        Data_140435570* pData = pUnit->pData;
        if (pData->HasFlag(0))
            return false;
        if (pData->HasFlag(1))
            return false;
        if ( pState->bEnabled && pState->nMode == 1 && !pState->bBlocked)
            return true;
    }
    return false;
}
