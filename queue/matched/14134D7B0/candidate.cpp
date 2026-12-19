#include <intrin.h>
struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Shared_14134D7B0{virtual void Slot0();virtual void Slot1();virtual void ReleaseValue();virtual void ReleaseControl();long nRefs,nWeak;};
struct Node_14134D7B0{Node_14134D7B0* p0;Node_14134D7B0* pRight;Node_14134D7B0* pLeft;char unk18[0x18];Shared_14134D7B0* pShared;};
// 0x000000014134D7B0
void sub_000000014134D7B0(void* pTree,Node_14134D7B0* pNode)
{
 while(pNode){sub_000000014134D7B0(pTree,pNode->pRight);Node_14134D7B0* pNext=pNode->pLeft;Shared_14134D7B0* pShared=pNode->pShared;if(pShared && _InterlockedExchangeAdd(&pShared->nRefs,-1)==1){pShared->ReleaseValue();if(_InterlockedExchangeAdd(&pShared->nWeak,-1)==1)pShared->ReleaseControl();}sub_0000000140BB4BD0()->Free(pNode);pNode=pNext;}
}
