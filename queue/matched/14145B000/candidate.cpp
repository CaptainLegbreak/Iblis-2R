#include <intrin.h>
struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Shared_14145B000{virtual void Slot0();virtual void Slot1();virtual void ReleaseValue();virtual void ReleaseControl();long nRefs,nWeak;};
struct Node_14145B000{Node_14145B000* p0;Node_14145B000* pRight;Node_14145B000* pLeft;char unk18[0x10];Shared_14145B000* pShared;};
// 0x000000014145B000
void sub_000000014145B000(void* pTree,Node_14145B000* pNode)
{
 while(pNode){sub_000000014145B000(pTree,pNode->pRight);Node_14145B000* pNext=pNode->pLeft;Shared_14145B000* pShared=pNode->pShared;if(pShared && _InterlockedExchangeAdd(&pShared->nRefs,-1)==1){pShared->ReleaseValue();if(_InterlockedExchangeAdd(&pShared->nWeak,-1)==1)pShared->ReleaseControl();}sub_0000000140B3AC60()->Free(pNode);pNode=pNext;}
}

