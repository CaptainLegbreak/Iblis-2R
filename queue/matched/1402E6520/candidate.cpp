struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct Allocator_1402E6520 { virtual void Slot0(); virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment); };
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct Node_1402E6520 { void* p00; void* p08; void* p10; void* p18; void* p20; void* p28; Node_1402E6520* pNext; };
struct List_1402E6520 { int nUnk00; int nCount; char aUnk08[0x50]; Node_1402E6520* pHead; };
// 0x00000001402E6520
void sub_00000001402E6520(List_1402E6520* pList, int nCount)
{
    pList->nCount = nCount;
    if (nCount <= 0)
        return;
    for (unsigned long long n = (unsigned int)nCount; n; --n)
    {
        Node_1402E6520* pOld = pList->pHead;
        sub_00000001407D0100();
        Node_1402E6520* pNode = (Node_1402E6520*)((Allocator_1402E6520*)((char*)&allocator))->Alloc(sizeof(Node_1402E6520), 16);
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
