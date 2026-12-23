extern "C" long _InterlockedExchangeAdd(volatile long*,long);
#pragma intrinsic(_InterlockedExchangeAdd)
struct RefCount_140597630 { virtual void Slot0();virtual void Slot1();virtual void Destroy();virtual void DeleteThis(); volatile long nUses,nWeaks; };
struct Owner_140597630 { char unk0[0x110]; RefCount_140597630* pFirst; char unk118[0x10]; RefCount_140597630* pSecond; };
struct Object_140066270;
void sub_0000000140066270(Object_140066270* pThis);   // 0x0000000140066270
// 0x0000000140597630
void sub_0000000140597630(Owner_140597630* pOwner)
{
{ RefCount_140597630* pRef=pOwner->pSecond; if(pRef && _InterlockedExchangeAdd(&pRef->nUses,-1)==1) { pRef->Destroy(); long nWeaks=_InterlockedExchangeAdd(&pRef->nWeaks,-1); if(nWeaks-1==0) pRef->DeleteThis(); } }
{ RefCount_140597630* pRef=pOwner->pFirst; if(pRef && _InterlockedExchangeAdd(&pRef->nUses,-1)==1) { pRef->Destroy(); long nWeaks=_InterlockedExchangeAdd(&pRef->nWeaks,-1); if(nWeaks-1==0) pRef->DeleteThis(); } }
 sub_0000000140066270((Object_140066270*)pOwner);
}

