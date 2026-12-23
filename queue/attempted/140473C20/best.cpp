#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SkillListStrc;
struct D2StatListStrc;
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
    char p008[0x40];
    unsigned int dwFlags;                   // 0x048
    char p04C[0x4];
    int nPathType;                          // 0x050
    int nPrevPathType;                      // 0x054
    char p058[0xC];
    int nMoveMask;                          // 0x064
    char p068[0x8];
    D2UnitStrc* pTargetUnit;                // 0x070
    char p078[0x4C];
    int nDirOffset;                         // 0x0C4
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
    char p000[0x38];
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
    char p040[0xC];
    int dwSeqCurrentFrame;                  // 0x04C
    int nSeqFrame;                          // 0x050
    char p054[0x10];
    int nFrameCount;                        // 0x064
    char p068[0x20];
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
    char p000[0xF98];
    int nMonsterCount;                      // 0xF98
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
struct UnitEvent
{
    unsigned char type;                    // 0x00
    char p01[0x37];
    UnitEvent* pNext;                       // 0x38
};
struct D2LevelStrc_2
{
    char p000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2RoomDataStrc
{
    char p00[0x90];
    D2LevelStrc_2* pLevel;                  // 0x90
};
struct D2ActiveRoomStrc
{
    char p00[0x18];
    D2RoomDataStrc* data;                   // 0x18
};
struct Record_14006CAE0
{
    char p00[0x32];
    short nBaseId;                          // 0x32
};
struct D2SkillNode_140473C20
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    char p08[0xC];
    unsigned int nFlags;                    // 0x14
    char p18[0xC];
    int nParam1;                            // 0x24
    int nParam2;                            // 0x28
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pCallback, int nArg1, int nArg2, int nArg3);   // 0x0000000140336310
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x000000014026CF30
void COLLISION_ResetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nCollisionPattern, int nCollisionMask);   // 0x00000001402AC750
void sub_000000014026CC80(D2DynamicPathStrc* pPath, int nFlags);   // 0x000000014026CC80
void sub_000000014026CD40(D2DynamicPathStrc* pPath, int nType);   // 0x000000014026CD40
void SUNIT_SetUninterruptable(D2UnitStrc* pUnit, int bSet);   // 0x000000014037A2E0
void sub_00000001403BAE30(D2UnitStrc* pUnit, int nSkill);   // 0x00000001403BAE30
int sub_00000001402CAF80(D2UnitStrc* pUnit, int nX, int nY);   // 0x00000001402CAF80
void sub_0000000140379390(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode);   // 0x0000000140379390
int sub_00000001404739D0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillNode_140473C20* pSkill, int nX, int nY);   // 0x00000001404739D0

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline D2DynamicPathStrc* GetPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline void RemoveEvents(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pEvents; pEvent; pEvent = pNext)
    {
        pNext = pEvent->pNext;
        if (pEvent->type == nType)
            sub_0000000140335020(pGame, pEvent);
    }
}

inline void SetAnimFrame(D2UnitStrc* pUnit, int nFrame)
{
    pUnit->dwSeqCurrentFrame = (pUnit->dwSeqCurrentFrame & 0xFF) + (nFrame << 8);
    pUnit->nSeqFrame = pUnit->dwSeqCurrentFrame;
}

inline bool HasFlag(D2SkillNode_140473C20* pSkill, int nBit)
{
    return (pSkill->nFlags >> nBit) & 1;
}

inline int GetSkillId(D2SkillNode_140473C20* pSkill)
{
    return pSkill->pSkillsTxt->nSkillId;
}

inline int GetBaseId(D2UnitStrc* pUnit)
{
    int nId = pUnit->dwClassId;
    Record_14006CAE0* pMonStats = sub_000000014006CAE0(pUnit->tableIndex, nId);
    if (pMonStats)
        nId = pMonStats->nBaseId;
    return nId;
}

inline void SetTypeKnockback(D2DynamicPathStrc* pPath)
{
    pPath->dwFlags &= 0xFFF800FF;
    pPath->dwFlags |= 0x21900;
    pPath->nPathType = 7;
    pPath->nDirOffset = 0;
    D2_ASSERT(pPath->nPrevPathType != 11);
    D2_ASSERT(pPath->nPrevPathType != 8);
}

// SKILLS_Leap (1.14d 0x005DA120, body from Iblis-Codex): lands the leaping unit, or moves its frame on while it is in the air.
// 0x0000000140473C20
int sub_0000000140473C20(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillNode_140473C20* pSkill)
{
    D2DynamicPathStrc* pPath = GetPath(pUnit);
    if (!pPath)
        return 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return 0;
    D2_ASSERT(pSkill);
    const int nX = pSkill->nParam1;
    const int nY = pSkill->nParam2;
    const int nType = pUnit->dwUnitType;
    int nId = -1;
    if (nType == 1)
        nId = GetBaseId(pUnit);
    const int nBaseId = nId < 0 || nId >= GetTables(pGame->nItemsTxtVersion)->nMonsterCount ? -1 : nId;
    if (HasFlag(pSkill, 1))
    {
        const int nPattern = PATH_GetUnitCollisionPattern(pUnit);
        if (nType == 1)
        {
            COLLISION_ResetMaskWithPattern(pRoom, nX, nY, nPattern, 0x100);
            sub_000000014026CC80(pPath, 0x100);
            pPath->nMoveMask = 0x3C01;
            sub_000000014026CD40(pPath, 2);
            if (static_cast<short>(nBaseId) == 78)
                // the first argument is never read and the link removed it, so its value here is not known
                sub_00000001404739D0(nullptr, pUnit, pSkill, nX, nY);
            else
            {
                pSkill->nFlags = 0x200;
                pUnit->nFrameCount = (pUnit->nFrameCount & 0xFFFFFF00) - 0x100;
            }
        }
        else
        {
            COLLISION_ResetMaskWithPattern(pRoom, nX, nY, nPattern, 0x80);
            sub_000000014026CC80(pPath, 0x80);
            pPath->nMoveMask = 0x1C09;
            SetTypeKnockback(pPath);
            pSkill->nFlags = 0x200;
            RemoveEvents(pGame, pUnit, 1);
            Event(pGame, pUnit, 1, pGame->frame + 1, nullptr, 0, 0, 0);
        }
        SUNIT_SetUninterruptable(pUnit, 0);
        sub_00000001403BAE30(pUnit, GetSkillId(pSkill));
        return 1;
    }
    if (nType == 1)
    {
        int nFrame = 0;
        if (static_cast<short>(nBaseId) == 78)
            nFrame = 8;
        else if (static_cast<short>(nBaseId) == 540)
            nFrame = static_cast<unsigned int>(sub_00000001402CAF80(pUnit, nX, nY)) < 2 ? 12 : 10;
        SetAnimFrame(pUnit, nFrame);
        pUnit->nFrameCount = ((pUnit->nFrameCount >> 8) + 1) * 256;
    }
    else
        sub_0000000140379390(pGame, pUnit, 10);
    return 0;
}
