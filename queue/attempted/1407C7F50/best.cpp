extern "C" long _InterlockedCompareExchange(volatile long*,long,long);
#pragma intrinsic(_InterlockedCompareExchange)
struct RefCount_1404D9940 {
 virtual void Slot0();virtual void Slot1();virtual void Destroy();virtual void DeleteThis();
 volatile long nUses,nWeaks;
 bool IncrefNz(){long n=nUses;while(n){long old=_InterlockedCompareExchange(&nUses,n+1,n);if(old==n)return true;n=old;}return false;}
};
struct SharedPtr_1404D9940 { void* pObject;RefCount_1404D9940* pRep; };
void sub_00000001404D9940(SharedPtr_1404D9940*,SharedPtr_1404D9940*); // 0x00000001404D9940

// non-original: explicit bidirectional integer byte offsets reconstruct the target address arithmetic.
// 0x00000001407C7F50
void sub_00000001407C7F50(void*, SharedPtr_1404D9940* pFirst,SharedPtr_1404D9940* pLast,SharedPtr_1404D9940* pDest)
{
if(pFirst!=pLast) { unsigned long long backward=(unsigned long long)pFirst-(unsigned long long)pDest;unsigned long long forward=(unsigned long long)pDest-(unsigned long long)pFirst+8;for(;pFirst!=pLast;++pDest,++pFirst){pDest->pObject=pFirst->pObject;RefCount_1404D9940** ppRep=(RefCount_1404D9940**)((unsigned long long)pFirst+forward);RefCount_1404D9940* pRep=*(RefCount_1404D9940**)((unsigned long long)ppRep+backward);*ppRep=pRep;if(pRep&&!pRep->IncrefNz())pDest->pObject=nullptr;}}
sub_00000001404D9940(pDest,pDest);
}

