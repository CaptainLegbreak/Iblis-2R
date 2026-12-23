#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
    char unk0x2D4[0xCC4];
    int nMonStatsTxtRecordCount;            // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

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

struct Record_1401B75D0
{
    char unk0x00[0x12];
    unsigned char nStateFlags;              // 0x12
};
Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

__forceinline unsigned int* STATLIST_GetStateBits(D2StatListStrc* pStatList)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStatList) + 0xB30);
}

// The body of 0x000000014029D1C0 for a state that is turned on.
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
            Record_1401B75D0* pRecord = sub_00000001401B75D0(nVersion, nState);
            if (pRecord && (pRecord->nStateFlags & 2))
                pUnit->secondaryFlags |= 8;
        }
    }
    sub_00000001402AA2B0(pUnit);
}

struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x17];
    int nSkillId;                                // 0x18
    char unk0x1C[0x1C];
    UnitEvent* next;                        // 0x38
};
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020

struct Record_14006CAE0
{
    char unk0x00[0x32];
    short nBaseId;                          // 0x32
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nSkillId);   // 0x000000014006CAE0
struct Unit;
struct Owner;
void sub_0000000140281150(Unit* pUnit, Owner* pOwner);   // 0x0000000140281150
void sub_0000000140336660(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, int nArg5, int nArg6, int nArg7);   // 0x0000000140336660
void sub_0000000140441530(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiControlStrc* pAiControl, int nAiState);   // 0x0000000140441530

inline int MONSTERS_GetBaseId(unsigned char nVersion, int nMonsterId)
{
    const Record_14006CAE0* pMonStats = sub_000000014006CAE0(nVersion, nMonsterId);
    if (pMonStats)
        return pMonStats->nBaseId;
    return nMonsterId;
}

__forceinline short MONSTERS_GetValidBaseId(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1)
    {
    const int nBaseId = MONSTERS_GetBaseId(pUnit->nItemsTxtVersion, pUnit->dwClassId);
        if (nBaseId >= 0 && nBaseId < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nMonStatsTxtRecordCount)
            return nBaseId;
    }
    return -1;
}

inline int UNITS_GetUnitType(const D2UnitStrc* pUnit)
{
    int nUnitType = 6;
    if (pUnit)
        nUnitType = pUnit->dwUnitType;
    return nUnitType;
}

inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pUnit)
{
    if (!pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}

inline D2AiControlStrc* AIGENERAL_GetAiControl(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) == 1)
        return AIGENERAL_GetAiControlFromUnit(pUnit);
    return nullptr;
}

inline void EVENT_DeleteWithId(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nSkillId)
{
    if (!pUnit)
        return;
    UnitEvent* pEvent = pUnit->pLinkedUnits;
    while (pEvent)
    {
        UnitEvent* pNext = pEvent->next;
        if (pEvent->type == nEventType && (!nSkillId || pEvent->nSkillId == nSkillId))
            sub_0000000140335020(pGame, pEvent);
        pEvent = pNext;
    }
}

// Ties a monster of base class 492 to a target of base class 435 or 441: each becomes the other's owner, the monster gets state
// 143, a new timer and its own AI state.
// 0x0000000140462E40
void sub_0000000140462E40(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nEventId, int nArg5, int nArg6)
{
    if (!pUnit || !pTarget)
        return;
    if (MONSTERS_GetValidBaseId(pGame, pUnit) != 492)
        return;
    switch (MONSTERS_GetValidBaseId(pGame, pTarget))
    {
    case 435:
    case 441:
        break;
    default:
        return;
    }
    STATES_ToggleStateOn(pUnit, 143);
    sub_0000000140281150(reinterpret_cast<Unit*>(pUnit), reinterpret_cast<Owner*>(pTarget));
    sub_0000000140281150(reinterpret_cast<Unit*>(pTarget), reinterpret_cast<Owner*>(pUnit));
    EVENT_DeleteWithId(pGame, pUnit, 5, nEventId);
    // the callee never reads its fourth argument and the image doesn't set it: what was passed isn't known
    sub_0000000140336660(pGame, pUnit, 5, 0, nEventId, nArg5, nArg6);
    pUnit->dwFlagEx &= ~0xEu;
    sub_0000000140441530(pGame, pUnit, AIGENERAL_GetAiControl(pUnit), 16);
}
