// The AI block is freed through D2_DELETE_OBJECT: the heap init, its members' destructors (array at 0x88, then the member at 0x20), then the free.
// Frees what a monster owns before it leaves the game: its inventory (unless its MonStats row says to keep it), its
// timer, its AI state with the AI's lists and buffers, and its extra block; then hands it to 0x1403352F0.
#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct Inventory;
struct Obj_140284F60;
struct InventoryPtr_14037AD50
{
    Obj_140284F60* pObject;                 // 0x00
};
struct AiBuffer_1403AAC60
{
    char unk0x00[0x8];
    void* pData;                            // 0x08
};
struct AiListNode_1403AAC60
{
    char unk0x00[0x8];
    AiListNode_1403AAC60* pNext;            // 0x08
};
struct AiRingNode_1403AAC60
{
    AiRingNode_1403AAC60* pNext;            // 0x00
    AiRingNode_1403AAC60* pPrev;            // 0x08
};
struct AiMember20_14033A970;
void sub_000000014033A970(AiMember20_14033A970* pMember);   // 0x000000014033A970
// iblis: differs takes this file's view of the AI's member at +0x20, the same pointer
struct IAllocator_BB4BD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_BB4BD0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs a typed allocator view with the Free slot at 0x20, the same object
struct DynArray_1403AAC60
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~DynArray_1403AAC60()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
            pData = nullptr;
        }
    }
};
struct AiMember20_1403AAC60
{
    char aData[0x30];

    __forceinline ~AiMember20_1403AAC60()
    {
        sub_000000014033A970(reinterpret_cast<AiMember20_14033A970*>(this));
    }
};
struct MonsterAi_1403AAC60
{
    char unk0x00[0x20];
    AiMember20_1403AAC60 tMember20;         // 0x20
    AiRingNode_1403AAC60* pRingHead;        // 0x50
    AiRingNode_1403AAC60* pRingCurrent;     // 0x58
    char unk0x60[0x70 - 0x60];
    AiListNode_1403AAC60* pList;            // 0x70
    AiBuffer_1403AAC60* pBuffer;            // 0x78
    char unk0x80[0x88 - 0x80];
    DynArray_1403AAC60 tArray;              // 0x88

};
struct D2MonsterDataStrc
{
    char unk0x00[0x38];
    MonsterAi_1403AAC60* pAi;               // 0x38
    void* pPathInfo;                           // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x10 - 0x08];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x018[0x90 - 0x18];
    InventoryPtr_14037AD50 tInventory;      // 0x090
    char unk0x098[0xF8 - 0x98];
    void* pTimer;                           // 0x0F8
};
struct D2MonStatsTxt_14006CAE0
{
    char unk0x00[0x3D];
    unsigned char nFlags3D;                 // 0x3D
};
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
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
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

struct Game;
struct Unit;
struct Unit_14027D6D0;
struct Game_14041B130;
struct Game_140335020;
struct Room_140335020;
void sub_0000000140398E40(Game* pGame, Unit* pUnit);   // 0x0000000140398E40
D2MonStatsTxt_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
// iblis: differs returns this file's view of the MonStats row, only its +0x3D flag byte
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
void sub_0000000140392C20(D2GameStrc* pGame, Inventory* pInventory);   // 0x0000000140392C20
void sub_0000000140284FD0(Inventory* self);   // 0x0000000140284FD0
void sub_00000001403352F0(Game_140335020* pGame, Room_140335020* pRoom);   // 0x00000001403352F0

__forceinline void D2_FREE(void* pMemory)
{
    sub_00000001407D0100();
    allocator.pVtbl->Free(&allocator, pMemory);
}
__forceinline void D2_DELETE(void* const& pMemory)
{
    sub_00000001407D0100();
    if (pMemory)
        allocator.pVtbl->Free(&allocator, pMemory);
}
template <class T> __forceinline void D2_DELETE_OBJECT(T* pObject)
{
    sub_00000001407D0100();
    if (pObject)
    {
        pObject->~T();
        allocator.pVtbl->Free(&allocator, pObject);
    }
}
__forceinline int MonStatsFlag2(D2MonStatsTxt_14006CAE0* pRecord)
{
    if (pRecord)
        return pRecord->nFlags3D & 2;
    return 0;
}

// 0x00000001403AAC60
void sub_00000001403AAC60(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140398E40(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit));
    int nClassId = -1;
    if (pUnit)
        nClassId = pUnit->dwClassId;
    D2MonStatsTxt_14006CAE0* pMonStats = sub_000000014006CAE0(pGame->nItemsTxtVersion, nClassId);
    if (!MonStatsFlag2(pMonStats))
    {
        D2_ASSERT(pUnit);
        Inventory* pInventory = static_cast<Inventory*>(sub_000000014027D6D0(reinterpret_cast<Unit_14027D6D0*>(pUnit)));
        if (pInventory)
            sub_0000000140392C20(pGame, pInventory);
        Obj_140284F60* pOld = pUnit->tInventory.pObject;
        pUnit->tInventory.pObject = nullptr;
        if (pOld)
            sub_0000000140284FD0(reinterpret_cast<Inventory*>(pOld));
    }

    if (pUnit)
    {
        if (pUnit->pTimer)
            D2_FREE(pUnit->pTimer);
        D2MonsterDataStrc* pData = pUnit->dwUnitType == 1 ? pUnit->pMonsterData : nullptr;
        if (pData)
        {
            MonsterAi_1403AAC60* pAi = pData->pAi;
            if (pAi)
            {
                if (AiBuffer_1403AAC60* pBuffer = pAi->pBuffer)
                {
                    D2_DELETE(pBuffer->pData);
                    D2_FREE(pBuffer);
                }
                for (AiListNode_1403AAC60* pNode = pAi->pList; pNode;)
                {
                    AiListNode_1403AAC60* pNext = pNode->pNext;
                    D2_FREE(pNode);
                    pNode = pNext;
                }
                while (pAi->pRingCurrent)
                {
                    AiRingNode_1403AAC60* pNode = pAi->pRingHead;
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
    sub_00000001403352F0(reinterpret_cast<Game_140335020*>(pGame), reinterpret_cast<Room_140335020*>(pUnit));
}
