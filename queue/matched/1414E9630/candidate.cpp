#include <intrin.h>
struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Shared_1414E9630{virtual void Slot0();virtual void Slot1();virtual void ReleaseValue();virtual void ReleaseControl();long nRefs,nWeak;};
struct Node_1414E9630{Node_1414E9630* p0;Node_1414E9630* pRight;Node_1414E9630* pLeft;char unk18[0x10];Shared_1414E9630* pShared;};
// 0x00000001414E9630
void sub_00000001414E9630(void* pTree,Node_1414E9630* pNode)
{
 while(pNode){sub_00000001414E9630(pTree,pNode->pRight);Node_1414E9630* pNext=pNode->pLeft;Shared_1414E9630* pShared=pNode->pShared;if(pShared && _InterlockedExchangeAdd(&pShared->nRefs,-1)==1){pShared->ReleaseValue();if(_InterlockedExchangeAdd(&pShared->nWeak,-1)==1)pShared->ReleaseControl();}sub_0000000140BB4BD0()->Free(pNode);pNode=pNext;}
}

