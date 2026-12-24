extern "C" void* __cdecl memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned int nAlign);
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct Node_1402808F0
{
    char* pOwner;                   // 0x00
    int nValue;                     // 0x08
    char unk0x0C[4];
    int nCount;                     // 0x10
    char unk0x14[4];
    char* pOwnerData;               // 0x18
    Node_1402808F0* pNext;          // 0x20
};

// Adds a node for pOwner at the head of the list unless one is already there; the new node records the value,
// a count of 1 and the owner's data at +0x60.
// 0x00000001402808F0
void sub_00000001402808F0(Node_1402808F0** ppHead, char* pOwner, int nValue)
{
    for (Node_1402808F0* p = *ppHead; p; p = p->pNext)
    {
        if (p->pOwner == pOwner)
            return;
    }
    sub_000000014075F1C0();
    Node_1402808F0* pNode = (Node_1402808F0*)reinterpret_cast<IAllocator*>((char*)&allocator)->Alloc(0x28, 0x10);
    memset(pNode, 0, sizeof(*pNode));
    pNode->pNext = *ppHead;
    *ppHead = pNode;
    pNode->pOwnerData = pOwner + 0x60;
    pNode->nValue = nValue;
    pNode->nCount = 1;
    pNode->pOwner = pOwner;
}
