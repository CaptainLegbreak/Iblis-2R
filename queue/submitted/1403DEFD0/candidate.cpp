#include "D2Assert.h"

struct D2GameStrc;

struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    char unk0x10[0x88 - 0x10];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x128 - 0x90];
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x1BD - 0x12C];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStatesTxtRecordCount;              // 0x298
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char UNITS_GetItemsTxtVersion(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}

struct Record_140180910
{
    char unk0x00[0x12];
    unsigned char nStateFlags;              // 0x12
};
Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

__forceinline unsigned int* STATLIST_GetStateBits(D2StatListStrc* pStatList)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStatList) + 0xAF0);
}

// The body of 0x00000001402554A0 for a state that is turned on.
__forceinline void STATES_ToggleStateOn(D2UnitStrc* pUnit, int nState)
{
    if (nState >= DATATBLS_GetDataTables(UNITS_GetItemsTxtVersion(pUnit))->nStatesTxtRecordCount)
        return;
    D2StatListStrc* pStatList = pUnit->stats;
    if (pStatList && pStatList->dwFlags < 0)
    {
        const unsigned long long nIndex = static_cast<unsigned long long>(nState) >> 5;
        const unsigned int nMask = 1u << (nState & 31);
        const unsigned int nOld = STATLIST_GetStateBits(pStatList)[nIndex];
        STATLIST_GetStateBits(pStatList)[nIndex] = nMask | nOld;
        if (!(nOld & nMask))
        {
            const unsigned char nVersion = pUnit->nItemsTxtVersion;
            const unsigned long long nOffset = (DATATBLS_GetDataTables(nVersion)->nStatesTxtRecordCount + 31) / 32;
            STATLIST_GetStateBits(pStatList)[nOffset + nIndex] |= nMask;
            Record_140180910* pRecord = sub_0000000140180910(nVersion, nState);
            if (pRecord && (pRecord->nStateFlags & 2))
                pUnit->secondaryFlags |= 8;
        }
    }
    sub_0000000140262540(pUnit);
}

void* sub_00000001403E47F0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nFlag);   // 0x00000001403E47F0

inline int UNITS_GetMode(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->mode;
}

// Gives a unit in mode 0 skill 551 at level 1 and turns state 104 on for it.
// 0x00000001403DEFD0
void sub_00000001403DEFD0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (UNITS_GetMode(pUnit))
        return;
    sub_00000001403E47F0(pGame, pUnit, 551, 1, 1);
    STATES_ToggleStateOn(pUnit, 104);
}
