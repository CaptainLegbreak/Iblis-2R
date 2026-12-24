#include <intrin.h>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Shared_1405DED90{virtual void Slot0();virtual void Slot1();virtual void ReleaseValue();virtual void ReleaseControl();long nRefs,nWeak;};
struct Link_1405DED90{Link_1405DED90* pPrevious;Link_1405DED90* pNext;};
struct Node_1405DED90:Link_1405DED90{void* pValue;Shared_1405DED90* pShared;};
struct List_1405DED90:Link_1405DED90{unsigned long long nCount;};
// 0x00000001405DED90
void sub_00000001405DED90(List_1405DED90* pThis)
{
 Link_1405DED90* pLink=pThis->pNext;pThis->pNext=pThis;pThis->pPrevious=pThis;pThis->nCount=0;
 while(pLink!=pThis){Node_1405DED90* pNode=(Node_1405DED90*)pLink;Link_1405DED90* pNext=pNode->pNext;Shared_1405DED90* pShared=pNode->pShared;if(pShared && _InterlockedExchangeAdd(&pShared->nRefs,-1)==1){pShared->ReleaseValue();if(_InterlockedExchangeAdd(&pShared->nWeak,-1)==1)pShared->ReleaseControl();}sub_0000000140B3AC60()->Free(pNode);pLink=pNext;}
}
