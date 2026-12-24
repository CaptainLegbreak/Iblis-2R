#include <intrin.h>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Shared_1405DF770{virtual void Slot0();virtual void Slot1();virtual void ReleaseValue();virtual void ReleaseControl();long nRefs,nWeak;};
struct Link_1405DF770{Link_1405DF770* pPrevious;Link_1405DF770* pNext;};
struct Node_1405DF770:Link_1405DF770{void* pValue;void* pExtra;Shared_1405DF770* pShared;};
struct List_1405DF770:Link_1405DF770{unsigned long long nCount;};
// 0x00000001405DF770
void sub_00000001405DF770(List_1405DF770* pThis)
{
 Link_1405DF770* pLink=pThis->pNext;pThis->pNext=pThis;pThis->pPrevious=pThis;pThis->nCount=0;
 while(pLink!=pThis){Node_1405DF770* pNode=(Node_1405DF770*)pLink;Link_1405DF770* pNext=pNode->pNext;Shared_1405DF770* pShared=pNode->pShared;if(pShared && _InterlockedExchangeAdd(&pShared->nRefs,-1)==1){pShared->ReleaseValue();if(_InterlockedExchangeAdd(&pShared->nWeak,-1)==1)pShared->ReleaseControl();}sub_0000000140B3AC60()->Free(pNode);pLink=pNext;}
}

