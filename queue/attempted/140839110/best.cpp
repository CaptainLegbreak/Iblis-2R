extern "C" long _InterlockedCompareExchange(volatile long*,long,long);
#pragma intrinsic(_InterlockedCompareExchange)
struct RefCount_140548190 {
 virtual void Slot0();virtual void Slot1();virtual void Destroy();virtual void DeleteThis();
 volatile long nUses,nWeaks;
 bool IncrefNz(){long n=nUses;while(n){long old=_InterlockedCompareExchange(&nUses,n+1,n);if(old==n)return true;n=old;}return false;}
};
struct SharedPtr_140548190 { void* pObject;RefCount_140548190* pRep; };
void sub_0000000140548190(SharedPtr_140548190*,SharedPtr_140548190*); // 0x0000000140548190

// non-original: explicit bidirectional integer byte offsets reconstruct the target address arithmetic.
// 0x0000000140839110
void sub_0000000140839110(void*, SharedPtr_140548190* pFirst,SharedPtr_140548190* pLast,SharedPtr_140548190* pDest)
{
if(pFirst!=pLast) { unsigned long long backward=(unsigned long long)pFirst-(unsigned long long)pDest;unsigned long long forward=(unsigned long long)pDest-(unsigned long long)pFirst+8;for(;pFirst!=pLast;++pDest,++pFirst){pDest->pObject=pFirst->pObject;RefCount_140548190** ppRep=(RefCount_140548190**)((unsigned long long)pFirst+forward);RefCount_140548190* pRep=*(RefCount_140548190**)((unsigned long long)ppRep+backward);*ppRep=pRep;if(pRep&&!pRep->IncrefNz())pDest->pObject=nullptr;}}
sub_0000000140548190(pDest,pDest);
}

