#include <intrin.h>
struct RefCount_14089E520{virtual void Slot0();virtual void Slot1();virtual void Destroy();virtual void DeleteThis();long volatile nUses,nWeaks;};
struct Handle_14089E520{void* pObject;void* pControl;Handle_14089E520& operator=(const Handle_14089E520&); // 0x0000000140170660
~Handle_14089E520(){auto p=(RefCount_14089E520*)pControl;if(p && _InterlockedExchangeAdd(&p->nUses,-1)==1){p->Destroy();long n=_InterlockedExchangeAdd(&p->nWeaks,-1);if(n-1==0)p->DeleteThis();}}};
struct Body_1408F6BD0{void* pLink;Handle_14089E520 value;unsigned int nTag;};
struct Node_1408F6BD0{void* pHeader;Body_1408F6BD0 body;};
struct Owner_1408F6BD0{char unk0[0x20];unsigned int nTag;};
Node_1408F6BD0* sub_0000000140906970(Owner_1408F6BD0*,void**); // 0x0000000140906970
// 0x00000001408F6BD0
Body_1408F6BD0* sub_00000001408F6BD0(Owner_1408F6BD0* pOwner,void* pPosition,Handle_14089E520 tValue){void* pInitial=pPosition;Node_1408F6BD0* pNode=sub_0000000140906970(pOwner,&pPosition);Body_1408F6BD0* pBody=&pNode->body;pBody->pLink=pInitial;pNode->pHeader=pInitial;pBody->value=tValue;pBody->nTag=pOwner->nTag;return pBody;}

