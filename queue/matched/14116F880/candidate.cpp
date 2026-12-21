#include <cstring>

#pragma intrinsic(memcpy,memset)
struct IAllocator_415AEB00;
struct AllocatorVtbl_14009A6D0 { void* slot0; void* (*Allocate)(IAllocator_415AEB00*,unsigned long long,unsigned long long); void* slots10[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl_14009A6D0* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Element_14116F880 { unsigned long long nValue[4]; };
struct Deque_14116F880 { Element_14116F880** ppMap; unsigned long long nMapSize,nOffset,nSize; };
inline void* Allocate_14116F880(unsigned long long nSize) {
    IAllocator_415AEB00* pAllocator=sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*,unsigned long long,unsigned long long)=pAllocator->pVtbl->Allocate;
    return pfnAlloc(pAllocator,nSize,16);
}
// Returns an uninitialized append slot in a deque of 32-byte elements (8 to a block), growing the block map as
// necessary.
// 0x000000014116F880
Element_14116F880* sub_000000014116F880(Deque_14116F880* pThis) {
    if(((pThis->nOffset+pThis->nSize)&7)==0 && pThis->nMapSize<=((pThis->nSize+8)>>3)) {
        unsigned long long nNewSize=pThis->nMapSize;
        if(nNewSize) { const unsigned long long nRequired=nNewSize+1; while(nNewSize<nRequired) nNewSize*=2; }
        else nNewSize=8;
        Element_14116F880** ppNew=(Element_14116F880**)Allocate_14116F880(nNewSize*8);
        const unsigned long long nMapOffset=(pThis->nOffset>>3)&(pThis->nMapSize-1);
        memcpy(ppNew,pThis->ppMap+nMapOffset,(pThis->nMapSize-nMapOffset)*8);
        memcpy(ppNew+pThis->nMapSize-nMapOffset,pThis->ppMap,nMapOffset*8);
        memset(ppNew+pThis->nMapSize,0,(nNewSize-pThis->nMapSize)*8);
        Element_14116F880** ppOld=pThis->ppMap;
        IAllocator_415AEB00* pAllocator=sub_0000000140BB4BD0();
        pAllocator->pVtbl->Free(pAllocator,ppOld);
        pThis->nOffset&=7;
        pThis->ppMap=ppNew;
        pThis->nMapSize=nNewSize;
    }
    const unsigned long long nPosition=pThis->nOffset+pThis->nSize++;
    const unsigned long long nBlock=(nPosition>>3)&(pThis->nMapSize-1);
    if(!pThis->ppMap[nBlock]) pThis->ppMap[nBlock]=(Element_14116F880*)Allocate_14116F880(sizeof(Element_14116F880) * 8);
    return &pThis->ppMap[nBlock][nPosition&7];
}
