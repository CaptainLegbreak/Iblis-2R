#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SkillListStrc;
struct D2StatListStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2DynamicPathStrc
{
    union
    {
        unsigned int dwPrecisionX;
        struct { unsigned short nOffsetX, nX; };
    };                                      // 0x000
    union
    {
        unsigned int dwPrecisionY;
        struct { unsigned short nOffsetY, nY; };
    };                                      // 0x004
    char p008[0x8];
    unsigned short nAimX;                   // 0x010
    unsigned short nAimY;                   // 0x012
    char p014[0x34];
    unsigned int dwFlags;                   // 0x048
    char p04C[0x4];
    int nSkillId;                          // 0x050
    int nPreviousType;                      // 0x054
    char p058[0x18];
    D2UnitStrc* pTargetUnit;                // 0x070
    char p078[0x28];
    int bCollisionValid;                          // 0x0A0
    int nPreviousSpeed;                  // 0x0A4
    char p0A8[0x14];
    unsigned char nDistance;                 // 0x0BC
    unsigned char nLevel;                      // 0x0BD
    char p0BE[0x1];
    unsigned char nBF;                      // 0x0BF
    char p0C0[0x4];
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
    int n4C;                  // 0x04C
    int n50;                          // 0x050
    char p054[0x10];
    int nFrameCountPrecise;                        // 0x064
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
struct D2SkillNode_1404739D0
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    char p08[0xC];
    unsigned int nFlags;                    // 0x14
    int nStartX;                            // 0x18
    int nStartY;                            // 0x1C
};
struct D2PathPointStrc
{
    unsigned int nX;                        // 0x00
    unsigned int dwPrecisionY;                        // 0x04
};
// The unused first argument: the image stores the whole register in its home, writes the point over it and reads only that.
union FirstArg_1404739D0
{
    D2GameStrc* pGame;
    D2PathPointStrc tCenter;
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_000000014028BBE0(D2DynamicPathStrc* pPath, D2PathPointStrc tPoint, D2ActiveRoomStrc* pHintRoom);   // 0x000000014028BBE0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
void sub_000000014026B2A0(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, int nArg3, int nArg4);   // 0x000000014026B2A0
// iblis: differs the same objects under the type names this unit uses

inline D2DynamicPathStrc* GetPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline int GetLevelId(D2ActiveRoomStrc* pRoom)
{
    return pRoom->data->pLevel->nLevelId;
}

inline bool IsTown(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    }
    return false;
}

inline void SetAnimFrame(D2UnitStrc* pUnit, int nFrame)
{
    pUnit->n4C = (pUnit->n4C & 0xFF) + (nFrame << 8);
    pUnit->n50 = pUnit->n4C;
}

inline D2PathPointStrc GetCenter(D2DynamicPathStrc* pPath)
{
    D2PathPointStrc tPoint;
    tPoint.nX = (pPath->dwPrecisionX & 0xFFFF0000) + 0x8000;
    tPoint.dwPrecisionY = (pPath->dwPrecisionY & 0xFFFF0000) + 0x8000;
    return tPoint;
}

// The body of 0x000000014026CD40, with the flags its table holds for the type.
inline void SetPathType(D2DynamicPathStrc* pPath, int nType, unsigned int nFlags)
{
    if ((nFlags & 0x2000) && !(pPath->dwFlags & 0x4000))
        pPath->nPreviousType = pPath->nSkillId;
    if ((nFlags & 0x8000) && !(pPath->dwFlags & 0x10000))
        pPath->nPreviousSpeed = pPath->bCollisionValid;
    pPath->dwFlags &= 0xFFF800FF;
    pPath->dwFlags |= nFlags;
    pPath->nSkillId = nType;
    pPath->nDirOffset = 0;
    D2_ASSERT(pPath->nPreviousType != 11);
    D2_ASSERT(pPath->nPreviousType != 8);
}

inline bool IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    return pRoom && IsTown(GetLevelId(pRoom));
}

// SKILLS_ApplySandLeaperKnockback (name from Iblis-Codex): after the landing the sand leaper slides on past the point, away from
// where it came from.
// 0x00000001404739D0
int sub_00000001404739D0(FirstArg_1404739D0 tFirst, D2UnitStrc* pUnit, D2SkillNode_1404739D0* pSkill, int nX, int nY)
{
    if (!pSkill)
        return 0;
    D2DynamicPathStrc* pPath = GetPath(pUnit);
    if (!pPath)
        return 0;
    const int nStartX = pSkill->nStartX;
    if (!nStartX)
        return 0;
    const int nStartY = pSkill->nStartY;
    if (!nStartY)
        return 0;
    pSkill->nFlags = 1;
    const int nTargetX = 2 * nX - nStartX;
    const int nTargetY = 2 * nY - nStartY;
    SetAnimFrame(pUnit, 12);
    pUnit->nFrameCountPrecise = ((pUnit->nFrameCountPrecise >> 8) + 1) * 256;
    tFirst.tCenter.nX = (pPath->dwPrecisionX & 0xFFFF0000) + 0x8000;
    tFirst.tCenter.dwPrecisionY = (pPath->dwPrecisionY & 0xFFFF0000) + 0x8000;
    sub_000000014028BBE0(pPath, tFirst.tCenter, nullptr);
    pPath->nDistance = 5;
    pPath->nLevel = 5;
    pPath->nBF = 0;
    pPath->pTargetUnit = nullptr;
    if (IsRoomInTown(COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pUnit), nTargetX, nTargetY)))
        return 0;
    pPath->nAimX = nTargetX;
    pPath->nAimY = nTargetY;
    pPath->pTargetUnit = nullptr;
    SetPathType(pPath, 8, 0x1E600);
    pPath->nDistance = 5;
    sub_000000014026B2A0(pPath, pUnit, 0, 1);
    return 1;
}
