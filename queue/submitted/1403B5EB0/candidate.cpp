#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SkillListStrc;
struct D2StatListStrc;
struct D2StatListStrc
{
    char p000[0x1C];
    int nFlags;                             // 0x01C
    int nState;                             // 0x020
    float fDelay;                          // 0x024
    char p028[0xB08];
    unsigned int aStates[8];                // 0xB30
};
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x69];
    int frame;                              // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x000
    unsigned short nX;                      // 0x002
    unsigned short nOffsetY;                // 0x004
    unsigned short nY;                      // 0x006
    char p008[0x68];
    D2UnitStrc* pTargetUnit;                // 0x070
};
struct D2StaticPathStrc
{
    char p000[0x10];
    int nX;                                 // 0x010
    int nPosY;                              // 0x014
};
struct D2AiControlStrc
{
    char p000[0x60];
    D2GameStrc* pGame;                      // 0x060
    int dwOwnerGUIDEx;                      // 0x068
    int nOwnerType;                         // 0x06C
};
struct D2MonsterDataStrc
{
    char p000[0x1A];
    unsigned short wFlags;                  // 0x01A
    char p01C[0x1C];
    D2AiControlStrc* pAiControl;            // 0x038
};
struct D2MissileDataStrc
{
    char p000[0x30];
    int nTargetX;                           // 0x030
    int nTargetY;                           // 0x034
};
struct D2ClientStrc;
struct D2PlayerDataStrc
{
    char p000[0xF0];
    D2ClientStrc* pClient;                  // 0x0F0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    union { D2MonsterDataStrc* pMonsterData; D2MissileDataStrc* pMissileData; D2PlayerDataStrc* pPlayerData; };// 0x010
    char p018[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };// 0x038
    char p040[0x48];
    D2StatListStrc* stats;                  // 0x088
    char p090[0x48];
    void* pUnkD8;                           // 0x0D8
    char p0E0[0x20];
    D2SkillListStrc* pSkills;               // 0x100
    char p108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    int nNode;                              // 0x130
    char p134[0x14];
    UnitEvent* pEvents;                     // 0x148
    char p150[0x6D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2DataTablesStrc
{
    char p000[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct D2SkillsTxt
{
    short nSkillId;                         // 0x000
};
struct Record_1401B75D0
{
    char p00[0x12];
    unsigned char nStateFlags;              // 0x12
};
struct ModeChange
{
    int mode;                               // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* target;                     // 0x10
    int nX;                                 // 0x18
    int y;                                  // 0x1C
    unsigned char nDirection;               // 0x20
    unsigned char nEvent;                   // 0x21
    unsigned short unk22;                   // 0x22
    int nVelocity;                          // 0x24
    unsigned char nDistance;                // 0x28
    unsigned char bDone;                    // 0x29
    unsigned short unk2A;                   // 0x2A
};
struct Record_14006CAE0
{
    char p00[0x3C];
    unsigned char nFlags3C;                 // 0x3C
};

Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
void sub_00000001403E5120(D2UnitStrc* pUnit, int nMode, ModeChange* pChange);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pChange, int nArg);   // 0x00000001403E4A40
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x0000000140253420
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
D2StatListStrc* sub_0000000140254A60(D2UnitStrc* pUnit, int nState);   // 0x0000000140254A60
// iblis: differs the same objects under the type names this unit uses
void sub_0000000140255AD0(D2StatListStrc* pList, void (*pfnRemove)(unsigned char, D2UnitStrc*, int, D2StatListStrc*));   // 0x0000000140255AD0
// iblis: differs the callback takes the data version first, as 0x00000001403AEE60 is defined
void SKILLS_RemoveStateAndRefreshPassives(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x00000001403AEE60
// iblis: differs the same objects under the type names this unit uses
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pCallback, int nArg1, int nArg2, int nArg3);   // 0x0000000140336310
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline unsigned char GetVersion(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

inline D2StatListStrc* GetExtended(D2UnitStrc* pUnit)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return nullptr;
    if (pStatList->nFlags >= 0)
        return nullptr;
    return pStatList;
}

inline int GetType(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (GetType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState >= GetTables(pUnit->tableIndex)->nStates)
        return 0;
    D2StatListStrc* pStatList = GetExtended(pUnit);
    if (!pStatList)
        return 0;
    const unsigned int nBits = pStatList->aStates[nState >> 5] & (1u << (nState & 31));
    return nBits != 0;
}

// The body of 0x000000014029D1C0 for a state that is turned on.
__forceinline void ToggleStateOn(D2UnitStrc* pUnit, int nState)
{
    if (nState >= GetTables(GetVersion(pUnit))->nStates)
        return;
    D2StatListStrc* pStatList = pUnit->stats;
    if (pStatList && pStatList->nFlags < 0)
    {
        const unsigned long long nIndex = static_cast<unsigned long long>(nState) >> 5;
        const unsigned int nMask = 1u << (nState & 31);
        const unsigned int nOld = pStatList->aStates[nIndex];
        pStatList->aStates[nIndex] = nMask | nOld;
        if (!(nOld & nMask))
        {
            const unsigned char nVersion = pUnit->tableIndex;
            const unsigned long long nOffset = (GetTables(nVersion)->nStates + 31) / 32;
            pStatList->aStates[nOffset + nIndex] |= nMask;
            Record_1401B75D0* pRecord = sub_00000001401B75D0(nVersion, nState);
            if (pRecord && (pRecord->nStateFlags & 2))
                pUnit->secondaryFlags |= 8;
        }
    }
    sub_00000001402AA2B0(pUnit);
}

inline void SetExpiry(D2StatListStrc* pStatList, int nFrame)
{
    if (nFrame > 0)
        pStatList->nFlags |= 2;
    pStatList->fDelay = static_cast<float>(nFrame);
}

inline bool IsUnique(D2UnitStrc* pUnit)
{
    return pUnit->pMonsterData && (pUnit->pMonsterData->wFlags & 8);
}

inline int IsBoss(D2UnitStrc* pUnit)
{
    Record_14006CAE0* pMonStats = sub_000000014006CAE0(pUnit->tableIndex, pUnit->dwClassId);
    if (!pMonStats)
        return 0;
    return pMonStats->nFlags3C & 0x40;
}

// SKILLS_StunMonster (1.14d 0x00570420, body from Iblis-Codex): stops a monster that is neither unique nor a boss for 100 frames.
// 0x00000001403B5EB0
void sub_00000001403B5EB0(D2GameStrc* pGame, D2UnitStrc* pUnused, D2UnitStrc* pUnit)
{
    if (CheckState(pUnit, 54))
        return;
    if (GetType(pUnit) != 1 || IsUnique(pUnit) || IsBoss(pUnit))
        return;
    D2StatListStrc* pStatList = sub_0000000140254A60(pUnit, 100);
    const int nFrame = pGame->frame + 100;
    if (!pStatList)
    {
        pStatList = AllocState(2, nFrame, pUnit->dwUnitType, pUnit->id);
        if (pStatList)
        {
            Event(pGame, pUnit, 12, nFrame, nullptr, 0, 0, 0);
            pStatList->nState = 21;
            sub_0000000140255AD0(pStatList, SKILLS_RemoveStateAndRefreshPassives);
            Merge(pUnit, pStatList, 1);
            ToggleStateOn(pUnit, 21);
        }
    }
    else
    {
        SetExpiry(pStatList, nFrame);
        Event(pGame, pUnit, 12, nFrame, nullptr, 0, 0, 0);
    }
    ModeChange tChange;
    sub_00000001403E5120(pUnit, 1, &tChange);
    sub_00000001403E4A40(pGame, &tChange, 1);
    pUnit->dwFlagEx &= ~1u;
}
