#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2UnitStrc;
struct D2StatListStrc
{
    char unk0x00[0x1C];
    unsigned int dwFlags;                   // 0x1C
    char unk0x20[0x4];
    float fDelay;                    // 0x24
};
struct D2DataTablesStrc
{
    char unk0x000[0x450];
    short* states;                         // 0x488
    long long nStatesRecordCount;                      // 0x490
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

unsigned int sub_0000000140255660(D2UnitStrc* pUnit, int nState);   // 0x0000000140255660
struct Unit_14020EC20;
struct Entry_14020EC20;
Entry_14020EC20* sub_000000014020EC20(Unit_14020EC20* pUnit, int nState);   // 0x000000014020EC20
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000

inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;

    if (nValue > 0x100000)
    {
        if (nDivisor > nValue >> 4)
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nValue / nDivisor * nMultiplier;
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > nMultiplier >> 4)
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nMultiplier / nDivisor * nValue;
    }

    return nValue * nMultiplier / nDivisor;
}

inline void STATLIST_SetExpireFrame(D2GameStrc* pGame, D2UnitStrc* pUnit, D2StatListStrc* pStatList, int nExpireFrame)
{
    if (nExpireFrame > 0)
        pStatList->dwFlags |= 2;
    pStatList->fDelay = static_cast<float>(nExpireFrame);
    Event(pGame, pUnit, 12, nExpireFrame, nullptr, 0, 0, 0);
}

// Scales what is left of each listed state on the unit by a percentage. Nonzero when it changed one.
// 0x0000000140432830
int sub_0000000140432830(D2GameStrc* pGame, D2UnitStrc* pUnit, int nPercent)
{
    int bChanged = 0;
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(pGame->nItemsTxtVersion);
    short* pState = pTables->states;
    short* pEnd = pState + pTables->nStatesRecordCount;
    for (; pState != pEnd; ++pState)
    {
        const int nState = *pState;
        if (!sub_0000000140255660(pUnit, nState))
            continue;
        D2StatListStrc* pStatList = reinterpret_cast<D2StatListStrc*>(sub_000000014020EC20(reinterpret_cast<Unit_14020EC20*>(pUnit), nState));
        if (!pStatList)
            continue;
        const int nLeft = static_cast<int>(pStatList->fDelay) - pGame->dwGameFrame;
        STATLIST_SetExpireFrame(pGame, pUnit, pStatList, pGame->dwGameFrame + DATATBLS_ApplyRatio(nLeft, nPercent, 100));
        bChanged = 1;
    }
    return bChanged;
}
