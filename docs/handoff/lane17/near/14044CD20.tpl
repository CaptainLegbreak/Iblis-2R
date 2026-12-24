#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x69];
    unsigned int frame;                     // 0x170
};
struct D2LevelStrc
{
    char p000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char p00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char p00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short nY;                      // 0x06
    char p08[0x8];
    unsigned short nAimX;                   // 0x10
    unsigned short nAimY;                   // 0x12
    char p14[0x5C];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char p00[0x10];
    int nX;                                 // 0x10
    int nPosY;                              // 0x14
};
struct AiControl_14044CD20
{
    char p00[0x44];
    int nFrame;                             // 0x44
    char p48[0x8];
    struct AiNode* pNode;                   // 0x50
    char p58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int nOwnerId;                           // 0x68
    int nOwnerType;                         // 0x6C
    char p70[0x10];
    int nMinion;                            // 0x80
};
struct D2MonsterDataStrc
{
    char p00[0x38];
    AiControl_14044CD20* pAiControl;     // 0x38
};
struct UnitEvent
{
    unsigned char nType;                    // 0x00
    char p01[0x37];
    UnitEvent* pNext;                       // 0x38
};
struct StatList;
struct Record_1400F94C0;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char p018[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; }; // 0x038
    char p040[0x48];
    StatList* pStatList;                    // 0x088
    char p090[0x94];
    unsigned int dwFlagEx;                  // 0x124
    char p128[0x20];
    UnitEvent* pEvents;                     // 0x148
    char p150[0x6D];
    unsigned char tableIndex;               // 0x1BD
};
struct Record_1401B7560
{
    char p000[0x25];
    unsigned char nFlags25;                 // 0x025
    char p026[0xEA];
    short n110;                             // 0x110
    signed char nPetType;                   // 0x112
    signed char n113;                       // 0x113
    int nPetMax;                            // 0x114
    char p118[0x78];
    int dwCalc[4];                          // 0x190
};
struct DataTables_14044CD20
{
    char p0000[0xF98];
    int nMonsterCount;                      // 0x0F98
    char p0F9C[0x364];
    int nPetTypeCount;                      // 0x1300
};
struct DataTablesSlot_14044CD20
{
    DataTables_14044CD20* pTables;       // 0x00
    void* pUnused;                          // 0x08
};
extern DataTablesSlot_14044CD20 g_aDataTables[];   // 0x0000000141E14C40
// iblis: differs the same records under the type names this unit uses
struct Record_14006CAE0
{
    char p00[0x54];
    short n54;                              // 0x54
    signed char nSpawnX;                    // 0x56
    signed char nSpawnY;                    // 0x57
    signed char nSpawnMode;                 // 0x58
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0

struct AiParam_14044CD20
{
    int nType;                              // 0x00
    int nX;                                 // 0x04
    int nY;                                 // 0x08
    int nTargetX;                           // 0x0C
    int nTargetY;                           // 0x10
    int n14;                                // 0x14
};
struct AiNode
{
    AiNode* pNext;                          // 0x00
    AiNode* pPrev;                          // 0x08
    AiParam_14044CD20 tParam;                       // 0x10
};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
D2UnitStrc* sub_000000014044CA20(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, Record_1401B7560* pSkillsTxt, int nSkill, int nLevel);   // 0x000000014044CA20
// iblis: differs its eighth parameter only names the stack slot it uses as a local; callers pass seven
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, Record_1400F94C0* pRecord);   // 0x0000000140250F10
void sub_0000000140254410(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410
int sub_000000014037A5F0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nArg6, int nArg7);   // 0x000000014037A5F0
AiNode* sub_0000000140339860(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140339860
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pCallback, int nArg1, int nArg2, int nArg3);   // 0x0000000140336310
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
static __declspec(noinline) int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);
static __declspec(noinline) int sub_0000000140297F40(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY);
static __declspec(noinline) int sub_00000001403B6880(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY);

__forceinline DataTables_14044CD20* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

__forceinline int GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}

__forceinline int GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nPosY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}

inline D2DynamicPathStrc* GetPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline D2UnitStrc* GetPathTarget(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit)
{
    if (!pPath)
        return nullptr;
    D2UnitStrc* pTarget = pPath->pTargetUnit;
    return pTarget != pUnit ? pTarget : nullptr;
}

// The verified bodies of the callees that get the address of a local, kept here so the compiler sees that they do not
// keep it, as the original's whole-program build did.
// 0x00000001403B4750
static int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY)
{
    sub_0000000140378760(pGame, pUnit);
    D2DynamicPathStrc* pPath = GetPath(pUnit);
    D2UnitStrc* pTarget = GetPathTarget(pPath, pUnit);
    int nY = 0;
    if (pTarget)
    {
        *pX = GetX(pTarget);
        nY = GetY(pTarget);
    }
    else
    {
        *pX = pPath->nAimX;
        nY = pPath->nAimY;
    }
    *pY = nY;
    if (*pX && nY)
        return 1;
    return 0;
}

inline unsigned char GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

inline int GetMonsterCount(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit && pUnit->tableIndex >= 1 && pUnit->tableIndex <= 3);
    return g_aDataTables[pUnit->tableIndex].pTables->nMonsterCount;
}

// 0x0000000140297F40
static int sub_0000000140297F40(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY)
{
    if (bMonster && pUnit && pUnit->dwUnitType == 1)
    {
        Record_14006CAE0* pMonStats = sub_000000014006CAE0(pUnit->tableIndex, pUnit->dwClassId);
        if (pMonStats)
        {
            const int nSpawn = pMonStats->n54;
            if (pX)
                *pX = GetX(pUnit) + pMonStats->nSpawnX;
            if (pY)
                *pY = GetY(pUnit) + pMonStats->nSpawnY;
            if (pMode)
            {
                *pMode = pMonStats->nSpawnMode;
                if (static_cast<unsigned int>(*pMode) > 15)
                    *pMode = 1;
            }
            return nSpawn;
        }
    }
    else
    {
        Record_1401B7560* pSkillsTxt = sub_000000014006CD90(GetVersion(pUnit), nSkill);
        if (pSkillsTxt && pSkillsTxt->n110 >= 0 && pSkillsTxt->n110 < GetMonsterCount(pUnit))
        {
            if (pX)
                *pX = GetX(pUnit);
            if (pY)
                *pY = GetY(pUnit);
            if (pMode)
            {
                *pMode = pSkillsTxt->n113;
                if (static_cast<unsigned int>(*pMode) > 15)
                    *pMode = 1;
            }
            return pSkillsTxt->n110;
        }
    }
    return -1;
}

inline AiControl_14044CD20* GetControl(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
    {
        D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
        if (pMonsterData)
            return pMonsterData->pAiControl;
    }
    return nullptr;
}

// 0x00000001403B6880
static int sub_00000001403B6880(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY)
{
    const unsigned char nVersion = GetVersion(pUnit);
    int nMonster = sub_0000000140297F40(pUnit, bMonster, nSkill, nUnused, pMode, pX, pY);
    if (!(nMonster >= 0 && nMonster < GetTables(nVersion)->nMonsterCount))
    {
        nMonster = GetControl(pUnit)->nMinion;
        if (nMonster <= 0 |\
| nMonster >= GetTables(nVersion)->nMonsterCount)
            return -1;
    }
    return nMonster;
}

inline void RemoveEvents(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pEvents; pEvent; pEvent = pNext)
    {
        pNext = pEvent->pNext;
        if (pEvent->nType == nType)
            sub_0000000140335020(pGame, pEvent);
    }
}

inline int GetStat(D2UnitStrc* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->pStatList;
    if (!pStatList)
        return 0;
    Record_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, nStat << 16, pRecord);
}

__forceinline void Move(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nFlag)
{
    sub_000000014037A5F0(pGame, pUnit, pRoom, nX, nY, nFlag, 0);
}

inline int GetX2(D2UnitStrc* pUnit)
{
    int nX = 0;
    if (pUnit->dwUnitType == 2 |\
| pUnit->dwUnitType == 4 |\
| pUnit->dwUnitType == 5)
        nX = pUnit->pStaticPath->nX;
    else if (pUnit->pDynamicPath)
        nX = pUnit->pDynamicPath->nX;
    return nX;
}

inline int GetY2(D2UnitStrc* pUnit)
{
    int nY = 0;
    if (pUnit->dwUnitType == 2 |\
| pUnit->dwUnitType == 4 |\
| pUnit->dwUnitType == 5)
        nY = pUnit->pStaticPath->nPosY;
    else if (pUnit->pDynamicPath)
        nY = pUnit->pDynamicPath->nY;
    return nY;
}

__forceinline void SetPos(D2UnitStrc* pUnit, int* pX, int* pY)
{
    *pX = GetX(pUnit);
    *pY = GetY(pUnit);
}

inline void SetAiNode(D2UnitStrc* pUnit, AiNode* pNode)
{
    if (pUnit->dwUnitType == 1)
    {
        AiControl_14044CD20* pControl = pUnit->pMonsterData ? pUnit->pMonsterData->pAiControl : nullptr;
        if (pControl)
            pControl->pNode = pNode;
    }
}

// Makes the skill's pet where the unit stands, gives it the unit's level and sends it to the place the unit aims at.
// 0x000000014044CD20
int sub_000000014044CD20(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkill);
    if (pSkillsTxt)
    {
        int nMode;
        // the fourth argument is never read, and the link removed it
        if (sub_00000001403B6880(pUnit, 0, nSkill, {{1||0||pSkillsTxt->nFlags25||1000||nLevel}}, &nMode, nullptr, nullptr) < 0)
            return 0;
        if (pUnit)
            pUnit->dwFlagEx |= 0x40;
        int nX;
        int nY;
        if (!sub_00000001403B4750(pGame, pUnit, &nX, &nY))
            return 0;
        D2UnitStrc* pPet = sub_000000014044CA20(pGame, pUnit, 0, 0, pSkillsTxt, nSkill, nLevel);
        if (!pPet)
            return 0;
        sub_0000000140254410(pPet, 12, GetStat(pUnit, 12), 0);
        {{sub_000000014037A5F0(pGame, pPet, UNITS_GetRoom(pUnit), GetX(pUnit), GetY(pUnit), 0, 0);||const int nPosY = GetY(pUnit);
        const int nPosX = GetX(pUnit);
        sub_000000014037A5F0(pGame, pPet, UNITS_GetRoom(pUnit), nPosX, nPosY, 0, 0);||const int nPosY = GetY(pUnit);
        const int nPosX = GetX(pUnit);
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        sub_000000014037A5F0(pGame, pPet, pRoom, nPosX, nPosY, 0, 0);||Move(pGame, pPet, UNITS_GetRoom(pUnit), GetX(pUnit), GetY(pUnit), 0);||Move(pGame, pPet, UNITS_GetRoom(pUnit), GetX(pUnit), GetY(pUnit), false);}}
        AiNode tNode;
        tNode.tParam.n14 = 0;
        tNode.tParam.nType = 11;
        {{tNode.tParam.nX = GetX(pUnit);
        tNode.tParam.nY = GetY(pUnit);||SetPos(pUnit, &tNode.tParam.nX, &tNode.tParam.nY);||tNode.tParam.nX = GetX2(pUnit);
        tNode.tParam.nY = GetY2(pUnit);||int nUnitX = GetX(pUnit);
        tNode.tParam.nX = nUnitX;
        int nUnitY = GetY(pUnit);
        tNode.tParam.nY = nUnitY;}}
        tNode.tParam.nTargetX = nX;
        tNode.tParam.nTargetY = nY;
        AiNode* pNode = sub_0000000140339860(pGame, pPet);
        pNode->tParam = tNode.tParam;
        SetAiNode(pPet, pNode);
        RemoveEvents(pGame, pPet, 2);
        Event(pGame, pPet, 2, pGame->frame + 1, nullptr, 0, 0, 0);
        pPet->dwFlagEx &= ~8;
        return 1;
    }
    return 0;
}
