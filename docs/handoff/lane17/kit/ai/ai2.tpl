#include <new>
#include <string.h>
#include "D2Assert.h"

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
extern IAllocator_415AEB00 g_0000000141C1BEE0;   // 0x0000000141C1BEE0
struct D2UnitStrc;
struct D2GameStrc
{
    char p00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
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
extern void* g_0000000141647440[];   // 0x0000000141647440

typedef bool (*AiCondition)(D2UnitStrc* pUnit, int nState);
bool sub_00000001403F5E10(D2UnitStrc* pUnit, int nState);   // 0x00000001403F5E10
// iblis: differs the caller passes the state too, since the function is also stored as a condition that takes both

// A callable kept in place or on the heap; the value 1 means empty.
struct Function_1403F72B0
{
    Tagged14005F1C0 tSlot;                  // 0x00
    AiCondition pfCapture;                  // 0x08
    char ab10[0x18];                        // 0x10

    __forceinline Function_1403F72B0(AiCondition pfCondition)
    {
        pfCapture = pfCondition;
        tSlot.nValue = reinterpret_cast<unsigned long long>(g_0000000141647440);
    }
    __forceinline Function_1403F72B0(Function_1403F72B0&& tOther)
    {
        tSlot.nValue = 1;
        sub_000000014007FF80(&tSlot.nValue, &tOther.tSlot.nValue);
    }
    __forceinline ~Function_1403F72B0()
    {
        if (sub_0000000140064930_Object* pHeld = tSlot.Get())
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tSlot);
        }
    }
};
struct Entry_1403F72B0
{
    int nKey;                               // 0x00
    int unk04;                              // 0x04
    Function_1403F72B0 tFunction;           // 0x08

    __forceinline Entry_1403F72B0(int nState, Function_1403F72B0&& tOther) : nKey(nState), tFunction(static_cast<Function_1403F72B0&&>(tOther)) {}
};
struct Vector_00000001403F72B0
{
    Entry_1403F72B0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x00000001403F72B0
    __forceinline void Add(int nState, Function_1403F72B0&& tFunction)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (pData + nSize) Entry_1403F72B0(nState, static_cast<Function_1403F72B0&&>(tFunction));
        ++nSize;
    }
};
struct AiCommand
{
    AiCommand* pNext;                       // 0x00
    AiCommand* pPrev;                       // 0x08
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
    char p38[0xC];
    int nArgs[3];                           // 0x44
    AiCommand* pCommands;                   // 0x50
    AiCommand* pLastCommand;                // 0x58
};
struct D2MonsterDataStrc
{
    char p00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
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
struct Style_140377340;
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
Linked_140067150* sub_0000000140067150(unsigned char nVersion, int nIndex);   // 0x0000000140067150
void* sub_0000000140377340(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140377340
// iblis: differs the same object under the type this unit uses
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    D2UnitStrc* pTarget;                    // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    Record_1400670E0* pMonStats;            // 0x28
    Linked_140067150* pMonStats2;           // 0x30
    void* pStyle;                           // 0x38
};
struct Row
{
    void* p00;                              // 0x00
    AiFunction pfStart;                     // 0x08
    AiFunction pfThink;                     // 0x10
    AiFunction pfResume;                    // 0x18
};
Row* sub_00000001403F5D50(D2UnitStrc* pUnit, int nState);   // 0x00000001403F5D50
// iblis: differs the same object under the type this unit uses
void sub_00000001403F5A90(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pTickParam);   // 0x00000001403F5A90
struct AiModeStart
{
    void* p00;                              // 0x00
    void (*pfStart)(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pTickParam, AiFunction pfNext);   // 0x08
};
extern AiModeStart g_0000000141C3A730[2];   // 0x0000000141C3A730
struct D2DataTablesStrc
{
    char p000[0xF98];
    int nMonStatsTxtRecordCount;            // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
__forceinline D2AiControlStrc* GetAiControl(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pAiControl;
    return nullptr;
}
__forceinline void FreeCurrentCommand(D2UnitStrc* pUnit)
{
    D2AiControlStrc* pAiControl = GetAiControl(pUnit);
    if (!pAiControl)
        return;
    AiCommand* pCommand = pAiControl->pCommands;
    if (!pCommand)
        return;
    if (pCommand != pCommand->pNext)
    {
        if (pAiControl->pLastCommand == pCommand)
            pAiControl->pLastCommand = pCommand->pNext;
        pAiControl->pCommands = pCommand->pNext;
        pCommand->pPrev->pNext = pCommand->pNext;
        pCommand->pNext->pPrev = pCommand->pPrev;
    }
    else
    {
        pAiControl->pLastCommand = nullptr;
        pAiControl->pCommands = nullptr;
    }
    sub_000000014075F1C0();
    g_0000000141C1BEE0.pVtbl->Free(&g_0000000141C1BEE0, pCommand);
}
__forceinline void FreeAllCommands(D2UnitStrc* pUnit)
{
    D2AiControlStrc* pAiControl = GetAiControl(pUnit);
    if (pAiControl)
    {
        {{while (pAiControl->pLastCommand)
            FreeCurrentCommand(pUnit);||for (; pAiControl->pLastCommand != nullptr; )
            FreeCurrentCommand(pUnit);||if (pAiControl->pLastCommand)
        {
            do
                FreeCurrentCommand(pUnit);
            while (pAiControl->pLastCommand);
        } }}
    }
}
__forceinline AiModeStart* GetModeStart(int nMode)
{
    if (nMode < 0 |\
| nMode >= 2)
        return nullptr;
    return &g_0000000141C3A730[nMode];
}

// Puts a monster under the AI for a state: starts it with what the AI needs to know, and keeps the function that thinks
// for it. A state that can't be entered yet waits in the control's list.
// 0x00000001403F5EB0
void sub_00000001403F5EB0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiControlStrc* pAiControl, int nState)
{
    if (!pGame)
        return;
    if (!pUnit |\
| !pAiControl |\
| nState >= 18 |\
| pUnit->dwUnitType != 1)
        return;
    if (!sub_00000001403F5E10(pUnit, nState) |\
| (pAiControl->tWaiting.nSize > 0 && !pAiControl->bReady))
    {
        Function_1403F72B0 tFunction(sub_00000001403F5E10);
        if (pUnit->dwUnitType == 1)
            pAiControl->tWaiting.Add(nState, static_cast<Function_1403F72B0&&>(tFunction));
        return;
    }
    const int nClassId = pUnit->dwClassId;
    if (nClassId >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nMonStatsTxtRecordCount)
        nState = 1;
    pAiControl->n10 = -1;
    if (pAiControl->pfThink)
    {
        const Row* pOldRow = sub_00000001403F5D50(pUnit, pAiControl->nState);
        if (pAiControl->pfThink == pOldRow->pfThink && pOldRow->pfResume)
        {
            pAiControl->nState = nState;
            pAiControl->n10 = 2;
            pAiControl->pfThink = pOldRow->pfResume;
            return;
        }
    }
    memset(pAiControl->nArgs, 0, sizeof(pAiControl->nArgs));
    FreeAllCommands(pUnit);
    const Row* pRow = sub_00000001403F5D50(pUnit, nState);
    if (!pRow)
        return;
    if (pRow->pfStart)
    {
        D2AiTickParamStrc tTickParam = {};
        tTickParam.pAiControl = pAiControl;
        tTickParam.pStyle = sub_0000000140377340(pGame, pUnit);
        tTickParam.pMonStats = sub_00000001400670E0(pGame->nItemsTxtVersion, nClassId);
        tTickParam.pMonStats2 = sub_0000000140067150(pGame->nItemsTxtVersion, nClassId);
        if (!tTickParam.pMonStats |\
| !tTickParam.pMonStats2)
            return;
        pAiControl->n10 = 0;
        AiModeStart* pModeStart = GetModeStart(tTickParam.pAiControl->nMode);
        if (pModeStart && pModeStart->pfStart)
            pModeStart->pfStart(pGame, pUnit, &tTickParam, pRow->pfStart);
        else
            pRow->pfStart(pGame, pUnit, &tTickParam);
    }
    AiFunction pfThink = pRow->pfThink;
    if (!pfThink)
        pfThink = sub_00000001403F5A90;
    pAiControl->nState = nState;
    pAiControl->n10 = 1;
    pAiControl->pfThink = pfThink;
}
