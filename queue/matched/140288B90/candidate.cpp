// Appends a node holding nValue to a checked list (magic 0x01020304) and counts it.
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

struct Allocator_140288B90
{
    virtual void Slot00();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);   // 0x08
};

struct Node_140288B90
{
    int nUsed;                              // 0x00
    int nValue;                             // 0x04
    void* p08;                              // 0x08
    Node_140288B90* pNext;                  // 0x10
};

struct List_140288B90
{
    unsigned int dwMagic;                   // 0x00
    char unk0x04[0x50 - 0x04];
    Node_140288B90* pHead;                  // 0x50
    Node_140288B90* pTail;                  // 0x58
    int nCount;                             // 0x60
};

// 0x0000000140288B90
void sub_0000000140288B90(List_140288B90* pList, int nValue)
{
    if (!pList || pList->dwMagic != 0x1020304)
        return;

    Node_140288B90* pTail = pList->pTail;
    sub_00000001407D0100();
    Node_140288B90* pNode = (Node_140288B90*)reinterpret_cast<Allocator_140288B90*>((char*)&allocator)->Alloc(0x18, 0x10);
    pNode->p08 = nullptr;
    pNode->nUsed = 1;
    pNode->nValue = nValue;
    pNode->pNext = nullptr;
    pList->pTail = pNode;
    if (pList->pHead == nullptr)
        pList->pHead = pNode;
    else
        pTail->pNext = pNode;
    if (pNode->nUsed != 0)
        ++pList->nCount;
}
