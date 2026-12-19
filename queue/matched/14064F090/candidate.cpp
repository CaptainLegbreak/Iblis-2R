#include <intrin.h>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Shared_14064F090{virtual void Slot0();virtual void Slot1();virtual void ReleaseValue();virtual void ReleaseControl();long nRefs,nWeak;};
struct Link_14064F090{Link_14064F090* pPrevious;Link_14064F090* pNext;};
struct Node_14064F090:Link_14064F090{void* pValue;void* pExtra;Shared_14064F090* pShared;};
struct List_14064F090:Link_14064F090{unsigned long long nCount;};
// 0x000000014064F090
void sub_000000014064F090(List_14064F090* pThis)
{
 Link_14064F090* pLink=pThis->pNext;pThis->pNext=pThis;pThis->pPrevious=pThis;pThis->nCount=0;
 while(pLink!=pThis){Node_14064F090* pNode=(Node_14064F090*)pLink;Link_14064F090* pNext=pNode->pNext;Shared_14064F090* pShared=pNode->pShared;if(pShared && _InterlockedExchangeAdd(&pShared->nRefs,-1)==1){pShared->ReleaseValue();if(_InterlockedExchangeAdd(&pShared->nWeak,-1)==1)pShared->ReleaseControl();}sub_0000000140BB4BD0()->Free(pNode);pLink=pNext;}
}

