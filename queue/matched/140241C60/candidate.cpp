// Appends a node holding nValue to a checked list (magic 0x01020304) and counts it.
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct Allocator_140241C60
{
    virtual void Slot00();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);   // 0x08
};

struct Node_140241C60
{
    int nUsed;                              // 0x00
    int nValue;                             // 0x04
    void* p08;                              // 0x08
    Node_140241C60* pNext;                  // 0x10
};

struct List_140241C60
{
    unsigned int dwMagic;                   // 0x00
    char unk0x04[0x50 - 0x04];
    Node_140241C60* pHead;                  // 0x50
    Node_140241C60* pTail;                  // 0x58
    int nCount;                             // 0x60
};

// 0x0000000140241C60
void sub_0000000140241C60(List_140241C60* pList, int nValue)
{
    if (!pList || pList->dwMagic != 0x1020304)
        return;

    Node_140241C60* pTail = pList->pTail;
    sub_000000014075F1C0();
    Node_140241C60* pNode = (Node_140241C60*)reinterpret_cast<Allocator_140241C60*>((char*)&allocator)->Alloc(0x18, 0x10);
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
