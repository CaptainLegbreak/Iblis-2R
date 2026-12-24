#include <intrin.h>
struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Shared_1412C6240{virtual void Slot0();virtual void Slot1();virtual void ReleaseValue();virtual void ReleaseControl();long nRefs,nWeak;};
struct Node_1412C6240{Node_1412C6240* p0;Node_1412C6240* pRight;Node_1412C6240* pLeft;char unk18[0x18];Shared_1412C6240* pShared;};
// 0x00000001412C6240
void sub_00000001412C6240(void* pTree,Node_1412C6240* pNode)
{
 while(pNode){sub_00000001412C6240(pTree,pNode->pRight);Node_1412C6240* pNext=pNode->pLeft;Shared_1412C6240* pShared=pNode->pShared;if(pShared && _InterlockedExchangeAdd(&pShared->nRefs,-1)==1){pShared->ReleaseValue();if(_InterlockedExchangeAdd(&pShared->nWeak,-1)==1)pShared->ReleaseControl();}sub_0000000140B3AC60()->Free(pNode);pNode=pNext;}
}
