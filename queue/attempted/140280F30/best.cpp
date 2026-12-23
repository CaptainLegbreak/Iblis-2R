// Iblis-Codex: UNITS_StoreOwnerInfo (Source/D2Common/UNITS/Units.cpp), with the state helpers inlined.
#include "D2Assert.h"

struct D2StatListStrc
{
    char aPad000[0x1C];
    int dwFlags;                            // 0x01C
    int nState;                             // 0x020
    char aPad024[0x44];
    D2StatListStrc* pNext;                  // 0x068
    char aPad070[0x60];
    D2StatListStrc* pFirst;                 // 0x0D0
    D2StatListStrc* pSecond;                // 0x0D8
    char aPad0E0[0xA50];
    unsigned int adwStates[1];              // 0xB30
};
struct D2UnitStrc
{
    int nType;                              // 0x000
    char aPad004[4];
    int nId;                                // 0x008
    char aPad00C[0x7C];
    D2StatListStrc* pStatListEx;            // 0x088
    char aPad090[0x58];
    int nOwnerType;                         // 0x0E8
    int nOwnerId;                           // 0x0EC
    char aPad0F0[0x38];
    unsigned int dwFlagsEx;                 // 0x128
    char aPad12C[0x91];
    unsigned char nVersion;                 // 0x1BD
};
struct Record_1401B75D0
{
    char aPad00[0x12];
    unsigned char dwFlags;                  // 0x12
};
struct D2DataTablesStrc
{
    char aPad000[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
D2StatListStrc* AllocState(unsigned int dwFlags, unsigned int nExpire, int nOwnerType, unsigned int nOwnerId);   // 0x0000000140253420
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int bUnk);   // 0x0000000140253E30
struct StatList;
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220

__forceinline D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
__forceinline void STATES_EnableState(D2UnitStrc* pUnit, int nState)
{
    if (nState < GetDataTables(pUnit->nVersion)->nStates)
    {
        D2StatListStrc* const pStatList = pUnit->pStatListEx;
        if (pStatList && pStatList->dwFlags < 0 && nState < 511)
        {
            const unsigned long long nIndex = static_cast<unsigned long long>(nState) >> 5;
            const unsigned int dwMask = 1u << (static_cast<unsigned int>(nState) & 31);
            const unsigned int dwOld = pStatList->adwStates[nIndex];
            pStatList->adwStates[nIndex] = dwOld | dwMask;
            if (!(dwOld & dwMask))
            {
                const unsigned char nVersion = pUnit->nVersion;
                const unsigned long long nOffset = (GetDataTables(nVersion)->nStates + 31) / 32;
                pStatList->adwStates[nIndex + nOffset] |= dwMask;
                Record_1401B75D0* const pRecord = sub_00000001401B75D0(nVersion, nState);
                if (pRecord && (pRecord->dwFlags & 2))
                    pUnit->dwFlagsEx |= 8;
            }
        }
        sub_00000001402AA2B0(pUnit);
    }
}
inline D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState)
{
    D2StatListStrc* const pStatListEx = pUnit->pStatListEx;
    if (pStatListEx && pStatListEx->dwFlags < 0 && nState)
    {
        for (D2StatListStrc* pStatList = pStatListEx->pFirst; pStatList; pStatList = pStatList->pNext)
        {
            if (pStatList->nState == nState)
                return pStatList;
        }
        for (D2StatListStrc* pStatList = pStatListEx->pSecond; pStatList; pStatList = pStatList->pNext)
        {
            if (pStatList->nState == nState)
                return pStatList;
        }
    }
    return nullptr;
}

// Remembers who owns the unit, on the unit and in the stats of the state that marks it.
// 0x0000000140280F30
void sub_0000000140280F30(D2UnitStrc* pUnit, int nOwnerType, int nOwnerId)
{
    if (!pUnit)
        return;
    pUnit->nOwnerType = nOwnerType;
    pUnit->nOwnerId = nOwnerId;
    if (pUnit->pStatListEx)
    {
        STATES_EnableState(pUnit, 98);
        D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, 98);
        if (!pStatList)
        {
            pStatList = AllocState(0, 0, pUnit->nType, pUnit->nId);
            if (!pStatList)
                return;
            pStatList->nState = 98;
            Merge(pUnit, pStatList, 1);
        }
        // non-original: held in a one-member struct, which gives the original's register choice
        struct { unsigned char n; } tVersion = { pUnit->nVersion };
        STATLIST_SetStatValue(tVersion.n, reinterpret_cast<StatList*>(pStatList), 353, nOwnerType, 0);
        STATLIST_SetStatValue(tVersion.n, reinterpret_cast<StatList*>(pStatList), 354, nOwnerId, 0);
    }
    pUnit->dwFlagsEx |= 0x400;
}
