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
struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
    virtual bool Invoke(D2UnitStrc** ppUnit, int* pState);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    sub_0000000140069E80_Object* Get()
    {
        return bHeap ? (sub_0000000140069E80_Object*)(nValue & ~1ull) : (sub_0000000140069E80_Object*)this;
    }
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

// A callable kept in place or on the heap.
struct Function_140442900
{
    Tagged14005F1C0 tSlot;                  // 0x00
    void* pfCapture;                        // 0x08
    char ab10[0x18];                        // 0x10

    __forceinline void Reset()
    {
        if (sub_0000000140069E80_Object* pHeld = tSlot.Get())
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tSlot);
        }
    }
    __forceinline Function_140442900& operator=(Function_140442900&& tOther)
    {
        Reset();
        sub_000000014008F8C0(&tSlot.nValue, &tOther.tSlot.nValue);
        return *this;
    }
    __forceinline ~Function_140442900()
    {
        Reset();
    }
    __forceinline bool operator()(D2UnitStrc* pUnit, int nState)
    {
        return tSlot.Get()->Invoke(&pUnit, &nState);
    }
};
struct Entry_140442900
{
    int nKey;                               // 0x00
    int unk04;                              // 0x04
    Function_140442900 tFunction;           // 0x08

    __forceinline Entry_140442900& operator=(Entry_140442900&& tOther)
    {
        nKey = tOther.nKey;
        tFunction = static_cast<Function_140442900&&>(tOther.tFunction);
        return *this;
    }
};
struct Vector_0000000140442900
{
    Entry_140442900* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Erase(Entry_140442900* pWhere)
    {
        Entry_140442900* pTo = pWhere;
        Entry_140442900* const pEnd = pData + nSize;
        for (Entry_140442900* pFrom = pWhere + 1; pFrom != pEnd; ++pTo, ++pFrom)
            *pTo = static_cast<Entry_140442900&&>(*pFrom);
        Entry_140442900* const pLast = pData + nSize;
        for (; pTo != pLast; ++pTo)
            pTo->~Entry_140442900();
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
    Vector_0000000140442900 tWaiting;       // 0x20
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
struct Record_14006CAE0;
struct Linked_14006CB50;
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
    Record_14006CAE0* pMonstatsTxt;         // 0x28
    Linked_14006CB50* pLinkedMonStats;      // 0x30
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
extern AiModeStart g_0000000141D2ACB0[2];   // 0x0000000141D2ACB0
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
Linked_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
Row* sub_00000001404413D0(D2UnitStrc* pUnit, int nState);   // 0x00000001404413D0
int sub_0000000140441AB0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam);   // 0x0000000140441AB0
int AITHINK_HandleMonsterAiPreActions(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam);   // 0x0000000140442320
D2UnitStrc* AITACTICS_FindTargetOrIdle(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pAiControl, int bUnused, int* pDistance, void* pbCombat, unsigned char nDifficulty);   // 0x000000014042BEC0
D2UnitStrc* sub_0000000140414D20(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pTargetArgs, int* pDistance, void* pSearchArgs, unsigned char nFlags);   // 0x0000000140414D20
void* sub_000000014042C090(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg3, void* pArg4, void* pArg5, unsigned char nArg6);   // 0x000000014042C090
void sub_0000000140441530(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiControlStrc* pAiControl, int nState);   // 0x0000000140441530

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
    return &g_0000000141D2ACB0[nMode];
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
// 0x00000001404424B0
void sub_00000001404424B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused3, int nUnused4, int nUnused5)
{
    D2AiTickParamStrc tTickParam = {};
    tTickParam.pAiControl = GetAiControl(pUnit);
    tTickParam.tStyle = GetStyle(pGame, pUnit);
    tTickParam.pMonstatsTxt = sub_000000014006CAE0(pGame->nItemsTxtVersion, UNITS_GetClassId(pUnit));
    tTickParam.pLinkedMonStats = sub_000000014006CB50(pGame->nItemsTxtVersion, UNITS_GetClassId(pUnit));
    if (!tTickParam.pMonstatsTxt || !tTickParam.pLinkedMonStats)
        return;
    AiModeStart* pModeStart = GetModeStart(tTickParam.pAiControl->nMode);
    tTickParam.pModeStart = pModeStart;
    if (sub_0000000140441AB0(pGame, pUnit, &tTickParam))
        return;
    const Row* pRow = sub_00000001404413D0(pUnit, tTickParam.pAiControl->nState);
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
        tTickParam.pTarget = sub_0000000140414D20(pGame, pUnit, tTickParam.pAiControl, &tTickParam.nTargetDistance, &tTickParam.bCombat, tTickParam.tStyle.nFirst);
        break;
    case 5:
        tTickParam.pTarget = static_cast<D2UnitStrc*>(sub_000000014042C090(pGame, pUnit, tTickParam.pAiControl, &tTickParam.nTargetDistance, &tTickParam.bCombat, tTickParam.tStyle.nFirst));
        if (tTickParam.pTarget)
            break;
        if (pModeStart && pModeStart->pfStart && RunsWithoutTarget(pModeStart->nKind))
            pModeStart->pfStart(pGame, pUnit, &tTickParam, nullptr);
        return;
    case 6:
        tTickParam.pTarget = static_cast<D2UnitStrc*>(sub_000000014042C090(pGame, pUnit, tTickParam.pAiControl, &tTickParam.nTargetDistance, &tTickParam.bCombat, tTickParam.tStyle.nFirst));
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
        Vector_0000000140442900& tWaiting = pAiControl->tWaiting;
        do
        {
            Entry_140442900* pEntry = tWaiting.pData;
            int nKey = pEntry->nKey;
            D2UnitStrc* pArg = pUnit;
            if (!pEntry->tFunction.tSlot.Get()->Invoke(&pArg, &nKey))
                break;
            sub_0000000140441530(pGame, pUnit, tTickParam.pAiControl, pEntry->nKey);
            tWaiting.Erase(pEntry);
        } while (tWaiting.nSize != 0);
    }
    tTickParam.pAiControl->bReady = false;
    if (tTickParam.pModeStart && tTickParam.pModeStart->pfStart)
        tTickParam.pModeStart->pfStart(pGame, pUnit, &tTickParam, tTickParam.pAiControl->pfThink);
    else
        tTickParam.pAiControl->pfThink(pGame, pUnit, &tTickParam);
}
