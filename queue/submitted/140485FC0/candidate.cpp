#include "D2Assert.h"

struct D2UnitStrc;
struct D2TargetNodeStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    char unk0x08[0x8];
    D2TargetNodeStrc* pNext;                // 0x10
};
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
    char unk0x174[0x206C];
    D2TargetNodeStrc* pTargetNodes[10];     // 0x21E0
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x2C];
    int nUnk34;                             // 0x34
    char unk0x38[0x38];
    D2UnitStrc* pTargetUnit;                // 0x70
    int nTargetType;                        // 0x78
    int nTargetId;                          // 0x7C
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
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    unsigned char nAct;                     // 0x018
    char unk0x19[0xF];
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

__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}


struct Path;
struct Unit;
struct D2ActiveRoomStrc;
typedef int (*AiTargetFilter)(D2UnitStrc* pUnit, D2UnitStrc* pTarget);
void sub_000000014026B2A0(Path* pPath, Unit* pUnit, int nArg3, int nArg4);   // 0x000000014026B2A0
void sub_000000014026CD40(D2DynamicPathStrc* pPath, int nPathType);   // 0x000000014026CD40
// iblis: differs D2DynamicPathStrc is the path that the definition calls Path
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int sub_0000000140283680(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x0000000140283680
int sub_0000000140413360(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413360
int sub_0000000140484BE0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiControlStrc* pAiControl, D2UnitStrc* pTarget, void* pArg5);   // 0x0000000140484BE0

inline void PATH_SetTargetUnit(D2DynamicPathStrc* pPath, D2UnitStrc* pTarget)
{
    pPath->pTargetUnit = pTarget;
    if (pTarget)
    {
        pPath->nTargetType = pTarget->dwUnitType;
        pPath->nTargetId = pTarget->dwUnitId;
    }
}

__forceinline D2DynamicPathStrc* UNITS_GetPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline int AITARGET_GetPlayerScore(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiControlStrc* pAiControl, D2UnitStrc* pTarget, void* pArg5)
{
    if (pTarget->mode == 17 || pTarget->mode == 0)
        return 0;
    return sub_0000000140484BE0(pGame, pUnit, pAiControl, pTarget, pArg5);
}

// Finds the best target for a monster by the score of 0x0000000140484BE0: among the players it may attack, then what else fights on their side
// in its act, and counts them. The best of the last list replaces it when it's close and the way to the first is shut.
// 0x0000000140485FC0
D2UnitStrc* sub_0000000140485FC0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiControlStrc* pAiControl, int* pBestScore, int* pTargetCount, void* pArg6, AiTargetFilter pfFilter)
{
    D2_ASSERT(pfFilter);
    UNITS_GetRoom(pUnit);
    D2TargetNodeStrc** ppNode = pGame->pTargetNodes;
    D2UnitStrc* pBest = nullptr;
    int nCount = 0;
    int nBestScore = 0;
    D2TargetNodeStrc* pNode = *ppNode;
    const int nX = UNITS_GetXPosition(pUnit);
    const int nY = UNITS_GetYPosition(pUnit);
    const unsigned char nAct = pUnit->nAct;
    for (int i = 0; i < 8; ++i)
    {
        if (pNode)
        {
            D2UnitStrc* pTarget = pNode->pUnit;
            D2_ASSERT(pTarget && pTarget->dwUnitType == 0);
            if (pfFilter(pUnit, pTarget))
            {
                int nScore = AITARGET_GetPlayerScore(pGame, pUnit, pAiControl, pTarget, pArg6);
                while (pNode)
                {
                    pNode = pNode->pNext;
                    if (nBestScore < nScore)
                    {
                        nBestScore = nScore;
                        pBest = pTarget;
                    }
                    ++nCount;
                    if (pNode)
                    {
                        pTarget = pNode->pUnit;
                        nScore = sub_0000000140484BE0(pGame, pUnit, pAiControl, pTarget, pArg6);
                    }
                }
            }
        }
        ++ppNode;
        pNode = *ppNode;
    }
    while (pNode)
    {
        D2UnitStrc* pTarget = pNode->pUnit;
        D2_ASSERT(pTarget);
        if (nAct == pTarget->nAct)
        {
            const int nScore = sub_0000000140484BE0(pGame, pUnit, pAiControl, pTarget, pArg6);
            if (nBestScore < nScore)
            {
                nBestScore = nScore;
                pBest = pTarget;
            }
            ++nCount;
        }
        pNode = pNode->pNext;
    }
    ++ppNode;
    pNode = *ppNode;
    D2UnitStrc* pOtherBest = nullptr;
    int nOtherScore = 0;
    while (pNode)
    {
        D2UnitStrc* pTarget = pNode->pUnit;
        D2_ASSERT(pTarget);
        if (nAct == pTarget->nAct)
        {
            const int nScore = sub_0000000140484BE0(pGame, pUnit, pAiControl, pTarget, pArg6);
            if (nOtherScore < nScore)
            {
                nOtherScore = nScore;
                pOtherBest = pTarget;
            }
        }
        pNode = pNode->pNext;
    }
    if (pOtherBest && sub_0000000140413360(pOtherBest, nX, nY) < 5 && !sub_0000000140283680(pUnit, pBest, 0, nullptr))
    {
        D2DynamicPathStrc* pPath = UNITS_GetPath(pUnit);
        PATH_SetTargetUnit(pPath, pBest);
        sub_000000014026CD40(pPath, 2);
        sub_000000014026B2A0(reinterpret_cast<Path*>(pPath), reinterpret_cast<Unit*>(pUnit), 0, 1);
        if (!pPath->nUnk34)
        {
            pBest = pOtherBest;
            nBestScore = nOtherScore;
        }
    }
    *pBestScore = nBestScore;
    *pTargetCount = nCount;
    return pBest;
}
