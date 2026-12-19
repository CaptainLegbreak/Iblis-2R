struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
struct Allocator_140A15F10 { virtual void Unknown00(); virtual void* Allocate(unsigned long long nSize,unsigned long long nAlign); };
struct Pool_140A15F10 { char pad00[0x10]; Allocator_140A15F10* pAllocator; };
struct Link_140A15F10 { Link_140A15F10* pNext; Link_140A15F10* pPrev; };
struct Node_140A15F10 : Link_140A15F10 {
    int nId,nUnused; void* pPayload; void* pExtra;

};
struct Registry_140A15F10 { Pool_140A15F10* pPool; Link_140A15F10 aHeads[3]; unsigned int nIndex; char pad3C[4]; _RTL_SRWLOCK lock; };
// Allocates and queues an intrusive-list entry under the registry lock.
// 0x0000000140A15F10
void sub_0000000140A15F10(Registry_140A15F10* pThis,int nId,void* pPayload) {
    Node_140A15F10* pNode=(Node_140A15F10*)pThis->pPool->pAllocator->Allocate(sizeof(Node_140A15F10),8);
    pNode->nUnused=0;
    pNode->pNext=pNode;
    pNode->pPrev=pNode;
    pNode->nId=nId;
    pNode->pPayload=pPayload;
    pNode->pExtra=nullptr;
    AcquireSRWLockExclusive(&pThis->lock);
    Link_140A15F10* pHead=&pThis->aHeads[pThis->nIndex];
    pNode->pPrev->pNext=pNode->pNext;
    pNode->pNext->pPrev=pNode->pPrev;
    pNode->pPrev=pHead->pPrev;
    pNode->pNext=pHead;
    pHead->pPrev=pNode;
    pNode->pPrev->pNext=pNode;
    ReleaseSRWLockExclusive(&pThis->lock);
}

