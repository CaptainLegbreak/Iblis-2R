#include "D2Assert.h"

struct Allocator_1401F7A30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);              // 0x20
};

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct Node_1401F7A30
{
    void* pData;                            // 0x00
    Node_1401F7A30* pNext;                  // 0x08
};

struct Owner_1401F7A30
{
    char unk0x00[0x28];
    Node_1401F7A30* pFirst;                 // 0x28
};

// Frees every node of the list at 0x28 through the global allocator and empties the list.
// 0x00000001401F7A30
void sub_00000001401F7A30(Owner_1401F7A30* pOwner)
{
    D2_ASSERT(pOwner);
    Node_1401F7A30* pNode = pOwner->pFirst;
    if (pNode)
    {
        do
        {
            Node_1401F7A30* pFree = pNode;
            pNode = pNode->pNext;
            sub_000000014075F1C0();
            reinterpret_cast<Allocator_1401F7A30*>((char*)&allocator)->Free(pFree);
        } while (pNode);
        pOwner->pFirst = pNode;
    }
}
