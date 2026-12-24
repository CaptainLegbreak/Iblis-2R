struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct Allocator_14029E710 { virtual void Slot0(); virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment); };
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct Node_14029E710 { void* p00; void* p08; void* p10; void* p18; void* p20; void* p28; Node_14029E710* pNext; };
struct List_14029E710 { int nUnk00; int nCount; char aUnk08[0x50]; Node_14029E710* pHead; };
// 0x000000014029E710
void sub_000000014029E710(List_14029E710* pList, int nCount)
{
    pList->nCount = nCount;
    if (nCount <= 0)
        return;
    for (unsigned long long n = (unsigned int)nCount; n; --n)
    {
        Node_14029E710* pOld = pList->pHead;
        sub_000000014075F1C0();
        Node_14029E710* pNode = (Node_14029E710*)((Allocator_14029E710*)((char*)&allocator))->Alloc(sizeof(Node_14029E710), 16);
        pNode->p00 = 0;
        pNode->p08 = 0;
        pNode->p10 = 0;
        pNode->p18 = 0;
        pNode->p20 = 0;
        pNode->p28 = 0;
        pList->pHead = pNode;
        pNode->pNext = pOld;
    }
}
