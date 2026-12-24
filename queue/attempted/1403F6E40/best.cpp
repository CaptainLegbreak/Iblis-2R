#include <new>
#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p000[0x101];
    unsigned char nGameType;                // 0x101
    char p102[2];
    unsigned char nDifficulty;              // 0x104
    char p105;
    unsigned char nItemsTxtVersion;         // 0x106
    char p107;
    int nValue108;                          // 0x108
};
struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
    virtual bool Invoke(D2UnitStrc** ppUnit, int* pState);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    sub_0000000140064930_Object* Get()
    {
        return bHeap ? (sub_0000000140064930_Object*)(nValue & ~1ull) : (sub_0000000140064930_Object*)this;
    }
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

// A callable kept in place or on the heap.
struct Function_1403F72B0
{
    Tagged14005F1C0 tSlot;                  // 0x00
    void* pfCapture;                        // 0x08
    char ab10[0x18];                        // 0x10

    __forceinline void Reset()
    {
        if (sub_0000000140064930_Object* pHeld = tSlot.Get())
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tSlot);
        }
    }
    __forceinline Function_1403F72B0& operator=(Function_1403F72B0&& tOther)
    {
        Reset();
        sub_000000014007FF80(&tSlot.nValue, &tOther.tSlot.nValue);
        return *this;
    }
    __forceinline ~Function_1403F72B0()
    {
        Reset();
    }
    __forceinline bool operator()(D2UnitStrc* pUnit, int nState)
    {
        return tSlot.Get()->Invoke(&pUnit, &nState);
    }
};
struct Entry_1403F72B0
{
    int nKey;                               // 0x00
    int unk04;                              // 0x04
    Function_1403F72B0 tFunction;           // 0x08

    __forceinline Entry_1403F72B0& operator=(Entry_1403F72B0&& tOther)
    {
        nKey = tOther.nKey;
        tFunction = static_cast<Function_1403F72B0&&>(tOther.tFunction);
        return *this;
    }
};
struct Vector_00000001403F72B0
{
    Entry_1403F72B0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Erase(Entry_1403F72B0* pWhere)
    {
        Entry_1403F72B0* pTo = pWhere;
        Entry_1403F72B0* const pEnd = pData + nSize;
        for (Entry_1403F72B0* pFrom = pWhere + 1; pFrom != pEnd; ++pTo, ++pFrom)
            *pTo = static_cast<Entry_1403F72B0&&>(*pFrom);
        Entry_1403F72B0* const pLast = pData + nSize;
        for (; pTo != pLast; ++pTo)
            pTo->~Entry_1403F72B0();
        --nSize;
    }
};
struct D2AiTickParamStrc;
typedef void (*AiFunction)(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pTickParam);
struct D2AiControlStrc
{
    int nState;                             // 0x00
    AiFunction pfThink;                     // 0x08
    int n10;                                // 0x10
    int nMode;                              // 0x14
    bool bReady;                            // 0x18
    Vector_00000001403F72B0 tWaiting;       // 0x20
};
struct Style_140377340
{
    int nValue;                             // 0x00
    unsigned char nFirst;                   // 0x04
    unsigned char nSecond;                  // 0x05
    unsigned char nThird;                   // 0x06
};
struct Block_140377340
{
    char aHeader[0x14];                     // 0x00
    Style_140377340 tStyle;                 // 0x14
    char aRest[0x38 - 0x1C];                // 0x1C
};
struct D2MonsterDataStrc
{
    char p00[0x30];
    unsigned char nFlags;                   // 0x30
    char p31[7];
    D2AiControlStrc* pAiControl;            // 0x38
    char p40[0x38];
    Block_140377340 tBlock;                 // 0x78
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char p008[8];
    D2MonsterDataStrc* pMonsterData;        // 0x010
};
struct Record_1400670E0;
struct Linked_140067150;
struct AiModeStart
{
    int nKind;                              // 0x00
    void (*pfStart)(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pTickParam, AiFunction pfNext);   // 0x08
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    void* p08;                              // 0x08
    D2UnitStrc* pTarget;                    // 0x10
    void* p18;                              // 0x18
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    Record_1400670E0* pMonstatsTxt;         // 0x28
    Linked_140067150* pLinkedMonStats;      // 0x30
    Style_140377340 tStyle;                 // 0x38
    AiModeStart* pModeStart;                // 0x40
};
struct Row
{
    int nSearch;                            // 0x00
    AiFunction pfStart;                     // 0x08
    AiFunction pfThink;                     // 0x10
    AiFunction pfResume;                    // 0x18
};
extern AiModeStart g_0000000141C3A730[2];   // 0x0000000141C3A730
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
Linked_140067150* sub_0000000140067150(unsigned char nVersion, int nIndex);   // 0x0000000140067150
Row* sub_00000001403F5D50(D2UnitStrc* pUnit, int nState);   // 0x00000001403F5D50
int sub_00000001403F6470(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam);   // 0x00000001403F6470
int AITHINK_HandleMonsterAiPreActions(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam);   // 0x00000001403F6CB0
D2UnitStrc* AITACTICS_FindTargetOrIdle(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pAiControl, int bUnused, int* pDistance, void* pbCombat, unsigned char nDifficulty);   // 0x00000001403D40F0
D2UnitStrc* sub_00000001403BC8A0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pTargetArgs, int* pDistance, void* pSearchArgs, unsigned char nFlags);   // 0x00000001403BC8A0
void* sub_00000001403D42C0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg3, void* pArg4, void* pArg5, unsigned char nArg6);   // 0x00000001403D42C0
void sub_00000001403F5EB0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiControlStrc* pAiControl, int nState);   // 0x00000001403F5EB0

__forceinline D2AiControlStrc* GetAiControl(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    D2MonsterDataStrc* pData = pUnit->dwUnitType == 1 ? pUnit->pMonsterData : nullptr;
    return pData ? pData->pAiControl : nullptr;
}

// The body of 0x0000000140377340.
__forceinline Style_140377340 GetStyle(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    Style_140377340 tStyle;
    tStyle.nFirst = pGame->nDifficulty;
    tStyle.nThird = pGame->nGameType;
    tStyle.nSecond = pGame->nItemsTxtVersion;
    tStyle.nValue = pGame->nValue108;
    if (!pUnit)
        return tStyle;
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData && (pUnit->pMonsterData->nFlags & 4))
    {
        Block_140377340 tBlock = pUnit->pMonsterData->tBlock;
        return tBlock.tStyle;
    }
    return tStyle;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwClassId : -1;
}

__forceinline AiModeStart* GetModeStart(int nMode)
{
    if (nMode < 0 || nMode >= 2)
        return nullptr;
    return &g_0000000141C3A730[nMode];
}

// Whether a mode's start also runs when no target was found.
inline bool RunsWithoutTarget(int nKind)
{
    switch (nKind)
    {
    case 0:
    case 2:
    case 6:
        return true;
    }
    return false;
}

// Lets a monster think: looks for its target the way its state asks for, leaves states that waited behind, and calls the AI function.
// 0x00000001403F6E40
void sub_00000001403F6E40(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused3, int nUnused4, int nUnused5)
{
    D2AiTickParamStrc tTickParam = {};
    tTickParam.pAiControl = GetAiControl(pUnit);
    tTickParam.tStyle = GetStyle(pGame, pUnit);
    tTickParam.pMonstatsTxt = sub_00000001400670E0(pGame->nItemsTxtVersion, UNITS_GetClassId(pUnit));
    tTickParam.pLinkedMonStats = sub_0000000140067150(pGame->nItemsTxtVersion, UNITS_GetClassId(pUnit));
    if (!tTickParam.pMonstatsTxt || !tTickParam.pLinkedMonStats)
        return;
    AiModeStart* pModeStart = GetModeStart(tTickParam.pAiControl->nMode);
    tTickParam.pModeStart = pModeStart;
    if (sub_00000001403F6470(pGame, pUnit, &tTickParam))
        return;
    const Row* pRow = sub_00000001403F5D50(pUnit, tTickParam.pAiControl->nState);
    switch (pRow->nSearch)
    {
    case 0:
        break;
    case 1:
    case 3:
        tTickParam.pTarget = AITACTICS_FindTargetOrIdle(pGame, pUnit, tTickParam.pAiControl, pRow->nSearch != 3, &tTickParam.nTargetDistance, &tTickParam.bCombat, tTickParam.tStyle.nFirst);
        if (tTickParam.pTarget)
            break;
        if (pModeStart && pModeStart->pfStart && RunsWithoutTarget(pModeStart->nKind))
            pModeStart->pfStart(pGame, pUnit, &tTickParam, nullptr);
        return;
    case 2:
        tTickParam.pTarget = sub_00000001403BC8A0(pGame, pUnit, tTickParam.pAiControl, &tTickParam.nTargetDistance, &tTickParam.bCombat, tTickParam.tStyle.nFirst);
        break;
    case 5:
        tTickParam.pTarget = static_cast<D2UnitStrc*>(sub_00000001403D42C0(pGame, pUnit, tTickParam.pAiControl, &tTickParam.nTargetDistance, &tTickParam.bCombat, tTickParam.tStyle.nFirst));
        if (tTickParam.pTarget)
            break;
        if (pModeStart && pModeStart->pfStart && RunsWithoutTarget(pModeStart->nKind))
            pModeStart->pfStart(pGame, pUnit, &tTickParam, nullptr);
        return;
    case 6:
        tTickParam.pTarget = static_cast<D2UnitStrc*>(sub_00000001403D42C0(pGame, pUnit, tTickParam.pAiControl, &tTickParam.nTargetDistance, &tTickParam.bCombat, tTickParam.tStyle.nFirst));
        break;
    default:
        if (pModeStart && pModeStart->pfStart && RunsWithoutTarget(pModeStart->nKind))
            pModeStart->pfStart(pGame, pUnit, &tTickParam, nullptr);
        return;
    }
    if (AITHINK_HandleMonsterAiPreActions(pGame, pUnit, &tTickParam))
        return;
    D2AiControlStrc* pAiControl = tTickParam.pAiControl;
    if (pAiControl->tWaiting.nSize > 0)
    {
        pAiControl->bReady = true;
        Vector_00000001403F72B0& tWaiting = pAiControl->tWaiting;
        do
        {
            Entry_1403F72B0* pEntry = tWaiting.pData;
            int nKey = pEntry->nKey;
            D2UnitStrc* pArg = pUnit;
            if (!pEntry->tFunction.tSlot.Get()->Invoke(&pArg, &nKey))
                break;
            sub_00000001403F5EB0(pGame, pUnit, tTickParam.pAiControl, pEntry->nKey);
            tWaiting.Erase(pEntry);
        } while (tWaiting.nSize != 0);
    }
    tTickParam.pAiControl->bReady = false;
    if (tTickParam.pModeStart && tTickParam.pModeStart->pfStart)
        tTickParam.pModeStart->pfStart(pGame, pUnit, &tTickParam, tTickParam.pAiControl->pfThink);
    else
        tTickParam.pAiControl->pfThink(pGame, pUnit, &tTickParam);
}
