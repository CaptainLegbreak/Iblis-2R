#include <new>

struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
};

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct Node_1401F79B0
{
    int nA;                                 // 0x00
    int nB;                                 // 0x04
    Node_1401F79B0* pNext;                  // 0x08
};

struct Flags_1401F79B0
{
    char unk0x00[0x88];
    int bDirty;                             // 0x88
};

struct Owner_1401F79B0
{
    char unk0x00[0x28];
    Node_1401F79B0* pHead;                  // 0x28
    char unk0x30[0x18];
    Flags_1401F79B0* pFlags;                // 0x48
};

// Pushes a new (nA, nB) node onto the owner's list and marks it dirty.
struct D2ActiveRoomStrc;

// 0x00000001401F79B0
void sub_00000001401F79B0(D2ActiveRoomStrc* pRoom, int nA, int nB)
{
    Owner_1401F79B0* pOwner = (Owner_1401F79B0*)pRoom;
    if (!pOwner)
        return;

    sub_000000014075F1C0();
    Node_1401F79B0* pNode = (Node_1401F79B0*)((D2AllocatorStrc*)((char*)&allocator))->Alloc(0x10, 0x10);
    pNode->pNext = nullptr;
    pNode->nA = nA;
    pNode->nB = nB;
    pNode->pNext = pOwner->pHead;
    pOwner->pHead = pNode;
    pOwner->pFlags->bDirty = 1;
}
