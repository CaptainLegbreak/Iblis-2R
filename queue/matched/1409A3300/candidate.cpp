struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
struct Allocator_1409A3300 { virtual void Unknown00(); virtual void* Allocate(unsigned long long nSize,unsigned long long nAlign); };
struct Pool_1409A3300 { char pad00[0x10]; Allocator_1409A3300* pAllocator; };
struct Link_1409A3300 { Link_1409A3300* pNext; Link_1409A3300* pPrev; };
struct Node_1409A3300 : Link_1409A3300 {
    int nId,nUnused; void* pPayload; void* pExtra;

};
struct Registry_1409A3300 { Pool_1409A3300* pPool; Link_1409A3300 aHeads[3]; unsigned int nIndex; char pad3C[4]; _RTL_SRWLOCK lock; };
// Allocates and queues an intrusive-list entry under the registry lock.
// 0x00000001409A3300
void sub_00000001409A3300(Registry_1409A3300* pThis,int nId,void* pPayload) {
    Node_1409A3300* pNode=(Node_1409A3300*)pThis->pPool->pAllocator->Allocate(sizeof(Node_1409A3300),8);
    pNode->nUnused=0;
    pNode->pNext=pNode;
    pNode->pPrev=pNode;
    pNode->nId=nId;
    pNode->pPayload=pPayload;
    pNode->pExtra=nullptr;
    AcquireSRWLockExclusive(&pThis->lock);
    Link_1409A3300* pHead=&pThis->aHeads[pThis->nIndex];
    pNode->pPrev->pNext=pNode->pNext;
    pNode->pNext->pPrev=pNode->pPrev;
    pNode->pPrev=pHead->pPrev;
    pNode->pNext=pHead;
    pHead->pPrev=pNode;
    pNode->pPrev->pNext=pNode;
    ReleaseSRWLockExclusive(&pThis->lock);
}

