// The AI block is freed through D2_DELETE_OBJECT: the heap init, its members' destructors (array at 0x88, then the member at 0x20), then the free.
// Frees what a monster owns before it leaves the game: its inventory (unless its MonStats row says to keep it), its
// timer, its AI state with the AI's lists and buffers, and its extra block; then hands it to 0x1402EB880.
#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct Inventory;
struct Obj_14023DF70;
struct InventoryPtr_14032F660
{
    Obj_14023DF70* pObject;                 // 0x00
};
struct AiBuffer_14035EEC0
{
    char unk0x00[0x8];
    void* pData;                            // 0x08
};
struct AiListNode_14035EEC0
{
    char unk0x00[0x8];
    AiListNode_14035EEC0* pNext;            // 0x08
};
struct AiRingNode_14035EEC0
{
    AiRingNode_14035EEC0* pNext;            // 0x00
    AiRingNode_14035EEC0* pPrev;            // 0x08
};
struct AiMember20_1402EFD20;
void sub_00000001402EFD20(AiMember20_1402EFD20* pMember);   // 0x00000001402EFD20
// iblis: differs takes this file's view of the AI's member at +0x20, the same pointer
struct IAllocator_BB4BD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_BB4BD0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs a typed allocator view with the Free slot at 0x20, the same object
struct DynArray_14035EEC0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~DynArray_14035EEC0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = nullptr;
        }
    }
};
struct AiMember20_14035EEC0
{
    char aData[0x30];

    __forceinline ~AiMember20_14035EEC0()
    {
        sub_00000001402EFD20(reinterpret_cast<AiMember20_1402EFD20*>(this));
    }
};
struct MonsterAi_14035EEC0
{
    char unk0x00[0x20];
    AiMember20_14035EEC0 tMember20;         // 0x20
    AiRingNode_14035EEC0* pRingHead;        // 0x50
    AiRingNode_14035EEC0* pRingCurrent;     // 0x58
    char unk0x60[0x70 - 0x60];
    AiListNode_14035EEC0* pList;            // 0x70
    AiBuffer_14035EEC0* pBuffer;            // 0x78
    char unk0x80[0x88 - 0x80];
    DynArray_14035EEC0 tArray;              // 0x88

};
struct D2MonsterDataStrc
{
    char unk0x00[0x38];
    MonsterAi_14035EEC0* pAi;               // 0x38
    void* pPathInfo;                           // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x10 - 0x08];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x018[0x90 - 0x18];
    InventoryPtr_14032F660 tInventory;      // 0x090
    char unk0x098[0xF8 - 0x98];
    void* pTimer;                           // 0x0F8
};
struct D2MonStatsTxt_1400670E0
{
    char unk0x00[0x3D];
    unsigned char nFlags3D;                 // 0x3D
};
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* apfn[4];
    void (*Free)(IAllocator_415AEB00*, void*);   // 0x20
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct Game;
struct Unit;
struct Unit_140236970;
struct Game_1403C2B40;
struct Game_1402EB5B0;
struct Room_1402EB5B0;
void sub_000000014034D920(Game* pGame, Unit* pUnit);   // 0x000000014034D920
D2MonStatsTxt_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
// iblis: differs returns this file's view of the MonStats row, only its +0x3D flag byte
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
void sub_00000001403479A0(D2GameStrc* pGame, Inventory* pInventory);   // 0x00000001403479A0
void sub_000000014023DFE0(Inventory* self);   // 0x000000014023DFE0
void sub_00000001402EB880(Game_1402EB5B0* pGame, Room_1402EB5B0* pRoom);   // 0x00000001402EB880

__forceinline void D2_FREE(void* pMemory)
{
    sub_000000014075F1C0();
    allocator.pVtbl->Free(&allocator, pMemory);
}
__forceinline void D2_DELETE(void* const& pMemory)
{
    sub_000000014075F1C0();
    if (pMemory)
        allocator.pVtbl->Free(&allocator, pMemory);
}
template <class T> __forceinline void D2_DELETE_OBJECT(T* pObject)
{
    sub_000000014075F1C0();
    if (pObject)
    {
        pObject->~T();
        allocator.pVtbl->Free(&allocator, pObject);
    }
}
__forceinline int MonStatsFlag2(D2MonStatsTxt_1400670E0* pRecord)
{
    if (pRecord)
        return pRecord->nFlags3D & 2;
    return 0;
}

// 0x000000014035EEC0
void sub_000000014035EEC0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014034D920(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit));
    int nClassId = -1;
    if (pUnit)
        nClassId = pUnit->dwClassId;
    D2MonStatsTxt_1400670E0* pMonStats = sub_00000001400670E0(pGame->nItemsTxtVersion, nClassId);
    if (!MonStatsFlag2(pMonStats))
    {
        D2_ASSERT(pUnit);
        Inventory* pInventory = static_cast<Inventory*>(sub_0000000140236970(reinterpret_cast<Unit_140236970*>(pUnit)));
        if (pInventory)
            sub_00000001403479A0(pGame, pInventory);
        Obj_14023DF70* pOld = pUnit->tInventory.pObject;
        pUnit->tInventory.pObject = nullptr;
        if (pOld)
            sub_000000014023DFE0(reinterpret_cast<Inventory*>(pOld));
    }

    if (pUnit)
    {
        if (pUnit->pTimer)
            D2_FREE(pUnit->pTimer);
        D2MonsterDataStrc* pData = pUnit->dwUnitType == 1 ? pUnit->pMonsterData : nullptr;
        if (pData)
        {
            MonsterAi_14035EEC0* pAi = pData->pAi;
            if (pAi)
            {
                if (AiBuffer_14035EEC0* pBuffer = pAi->pBuffer)
                {
                    D2_DELETE(pBuffer->pData);
                    D2_FREE(pBuffer);
                }
                for (AiListNode_14035EEC0* pNode = pAi->pList; pNode;)
                {
                    AiListNode_14035EEC0* pNext = pNode->pNext;
                    D2_FREE(pNode);
                    pNode = pNext;
                }
                while (pAi->pRingCurrent)
                {
                    AiRingNode_14035EEC0* pNode = pAi->pRingHead;
                    if (!pNode)
                        break;
                    if (pNode != pNode->pNext)
                    {
                        if (pAi->pRingCurrent == pNode)
                            pAi->pRingCurrent = pNode->pNext;
                        pAi->pRingHead = pNode->pNext;
                        pNode->pPrev->pNext = pNode->pNext;
                        pNode->pNext->pPrev = pNode->pPrev;
                    }
                    else
                    {
                        pAi->pRingCurrent = nullptr;
                        pAi->pRingHead = nullptr;
                    }
                    D2_FREE(pNode);
                }
                D2_DELETE_OBJECT(pAi);
            }
            void* pPathInfo = pData->pPathInfo;
            D2_DELETE(pPathInfo);
        }
    }
    sub_00000001402EB880(reinterpret_cast<Game_1402EB5B0*>(pGame), reinterpret_cast<Room_1402EB5B0*>(pUnit));
}
