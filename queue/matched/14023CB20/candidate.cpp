#include <new>

struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
};

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

struct Node_14023CB20
{
    int nA;                                 // 0x00
    int nB;                                 // 0x04
    Node_14023CB20* pNext;                  // 0x08
};

struct Flags_14023CB20
{
    char unk0x00[0x88];
    int bDirty;                             // 0x88
};

struct Owner_14023CB20
{
    char unk0x00[0x28];
    Node_14023CB20* pHead;                  // 0x28
    char unk0x30[0x18];
    Flags_14023CB20* pFlags;                // 0x48
};

// Pushes a new (nA, nB) node onto the owner's list and marks it dirty.
struct D2ActiveRoomStrc;

// 0x000000014023CB20
void sub_000000014023CB20(D2ActiveRoomStrc* pRoom, int nA, int nB)
{
    Owner_14023CB20* pOwner = (Owner_14023CB20*)pRoom;
    if (!pOwner)
        return;

    sub_00000001407D0100();
    Node_14023CB20* pNode = (Node_14023CB20*)((D2AllocatorStrc*)((char*)&allocator))->Alloc(0x10, 0x10);
    pNode->pNext = nullptr;
    pNode->nA = nA;
    pNode->nB = nB;
    pNode->pNext = pOwner->pHead;
    pOwner->pHead = pNode;
    pOwner->pFlags->bDirty = 1;
}
