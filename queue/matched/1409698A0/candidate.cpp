#include <intrin.h>
struct RefCount_14090FB40{virtual void Slot0();virtual void Slot1();virtual void Destroy();virtual void DeleteThis();long volatile nUses,nWeaks;};
struct Handle_14090FB40{void* pObject;void* pControl;Handle_14090FB40& operator=(const Handle_14090FB40&); // 0x00000001401ADFB0
~Handle_14090FB40(){auto p=(RefCount_14090FB40*)pControl;if(p && _InterlockedExchangeAdd(&p->nUses,-1)==1){p->Destroy();long n=_InterlockedExchangeAdd(&p->nWeaks,-1);if(n-1==0)p->DeleteThis();}}};
struct Body_1409698A0{void* pLink;Handle_14090FB40 value;unsigned int nTag;};
struct Node_1409698A0{void* pHeader;Body_1409698A0 body;};
struct Owner_1409698A0{char unk0[0x20];unsigned int nTag;};
Node_1409698A0* sub_0000000140979340(Owner_1409698A0*,void**); // 0x0000000140979340
// 0x00000001409698A0
Body_1409698A0* sub_00000001409698A0(Owner_1409698A0* pOwner,void* pPosition,Handle_14090FB40 tValue){void* pInitial=pPosition;Node_1409698A0* pNode=sub_0000000140979340(pOwner,&pPosition);Body_1409698A0* pBody=&pNode->body;pBody->pLink=pInitial;pNode->pHeader=pInitial;pBody->value=tValue;pBody->nTag=pOwner->nTag;return pBody;}

