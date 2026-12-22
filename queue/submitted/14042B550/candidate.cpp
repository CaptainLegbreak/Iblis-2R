extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "D2Assert.h"

struct IdList_14042B550
{
    int aIds[32];                               // 0x00
    unsigned short nCount;                      // 0x80

    bool Contains1(int nId) const
    {
        const int n = nCount;
        for (int i = 0; i < n; ++i)
            if (aIds[i] == nId)
                return true;
        return false;
    }
    bool Contains(int nId) const
    {
        const int n = nCount;
        for (int i = 0; i < n; ++i)
            if (aIds[i] == nId)
                return true;
        return false;
    }
};

struct State_14042B550
{
    char pad00[0x14];
    unsigned char n14;                          // 0x14
    char pad15[0x0B];
    IdList_14042B550 tList20;                   // 0x20
    IdList_14042B550 tListA4;                   // 0xA4
    IdList_14042B550 tList128;                  // 0x128
    bool Is1() const { return n14 == 1; }
};
struct Unit_14042B550
{
    int nType;                                  // 0x00
    int nClass;                                 // 0x04
    int nId;                                    // 0x08
};
struct Info_14042B550
{
    char pad00[0x0C];
    unsigned char nFlags;                       // 0x0C
};
struct Holder_14042B550
{
    Info_14042B550* pInfo;                      // 0x00
    bool IsA() const { return pInfo->nFlags & 1; }
    bool IsB() const { return pInfo->nFlags & 2; }
};

// Whether the skill may be used on the unit.
// 0x000000014042B550
bool sub_000000014042B550(State_14042B550* pState, short nSkill, Unit_14042B550* pUnit, Holder_14042B550* pHolder)
{
    const int nId = !pUnit ? -1 : pUnit->nId;
    if (nSkill == 0x109)
    {
        if (pState->tList20.Contains1(nId))
            return true;
        // non-original: compiler barrier, keeps the original order of the statements around it
        _ReadWriteBarrier();
        D2_ASSERT(pHolder);
        const unsigned char nFlags = pHolder->pInfo->nFlags;
        if ((nFlags & 1) || pState->n14 != 1 || (nFlags & 2))
            return false;
        return true;
    }
    if (nSkill == 0x9B)
    {
        D2_ASSERT(pHolder);
        const unsigned char nFlags = pHolder->pInfo->nFlags;
        if (nFlags & 1)
            return false;
        if (nFlags & 2)
            return true;
    }
    if (nSkill == 0x94)
    {
        if (pState->tListA4.Contains(nId))
            return true;
    }
    if (nSkill == 0x96)
    {
        if (pState->tList128.Contains(nId))
            return true;
    }
    return false;
}
