#include "D2Assert.h"

struct Allocator_14023CBA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);              // 0x20
};

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

struct Node_14023CBA0
{
    void* pData;                            // 0x00
    Node_14023CBA0* pNext;                  // 0x08
};

struct Owner_14023CBA0
{
    char unk0x00[0x28];
    Node_14023CBA0* pFirst;                 // 0x28
};

// Frees every node of the list at 0x28 through the global allocator and empties the list.
// 0x000000014023CBA0
void sub_000000014023CBA0(Owner_14023CBA0* pOwner)
{
    D2_ASSERT(pOwner);
    Node_14023CBA0* pNode = pOwner->pFirst;
    if (pNode)
    {
        do
        {
            Node_14023CBA0* pFree = pNode;
            pNode = pNode->pNext;
            sub_00000001407D0100();
            reinterpret_cast<Allocator_14023CBA0*>((char*)&allocator)->Free(pFree);
        } while (pNode);
        pOwner->pFirst = pNode;
    }
}
