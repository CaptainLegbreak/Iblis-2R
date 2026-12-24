extern "C" long _InterlockedExchangeAdd(volatile long*,long);
#pragma intrinsic(_InterlockedExchangeAdd)
struct RefCount_140528D00 { virtual void Slot0();virtual void Slot1();virtual void Destroy();virtual void DeleteThis(); volatile long nUses,nWeaks; };
struct Owner_140528D00 { char unk0[0x110]; RefCount_140528D00* pFirst; char unk118[0x10]; RefCount_140528D00* pSecond; };
struct Object_140061370;
void sub_0000000140061370(Object_140061370* pThis);   // 0x0000000140061370
// 0x0000000140528D00
void sub_0000000140528D00(Owner_140528D00* pOwner)
{
{ RefCount_140528D00* pRef=pOwner->pSecond; if(pRef && _InterlockedExchangeAdd(&pRef->nUses,-1)==1) { pRef->Destroy(); long nWeaks=_InterlockedExchangeAdd(&pRef->nWeaks,-1); if(nWeaks-1==0) pRef->DeleteThis(); } }
{ RefCount_140528D00* pRef=pOwner->pFirst; if(pRef && _InterlockedExchangeAdd(&pRef->nUses,-1)==1) { pRef->Destroy(); long nWeaks=_InterlockedExchangeAdd(&pRef->nWeaks,-1); if(nWeaks-1==0) pRef->DeleteThis(); } }
 sub_0000000140061370((Object_140061370*)pOwner);
}

