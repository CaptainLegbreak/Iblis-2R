#include <cstring>

#pragma intrinsic(memcpy,memset)
// Grows the block map of a deque of 8-byte elements (8 to a block): doubles the map until it has room for one more
// block (8 entries to start with), unrolls the used blocks to the front of the new map and clears the rest.
struct IAllocator_415AEB00;
struct AllocatorVtbl_140089FD0 { void* slot0; void* (*Allocate)(IAllocator_415AEB00*,unsigned long long,unsigned long long); void* slots10[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl_140089FD0* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Element_1407B06E0 { unsigned long long nValue; };
struct Deque_1407B06E0 { Element_1407B06E0** ppMap; unsigned long long nMapSize,nOffset,nSize; };
inline void* Allocate_1404AB010(unsigned long long nSize) {
    IAllocator_415AEB00* pAllocator=sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*,unsigned long long,unsigned long long)=pAllocator->pVtbl->Allocate;
    return pfnAlloc(pAllocator,nSize,16);
}
// 0x00000001404AB010
void sub_00000001404AB010(Deque_1407B06E0* pThis) {
    unsigned long long nNewSize=pThis->nMapSize;
    if(nNewSize) { const unsigned long long nRequired=nNewSize+1; while(nNewSize<nRequired) nNewSize*=2; }
    else nNewSize=8;
    Element_1407B06E0** ppNew=(Element_1407B06E0**)Allocate_1404AB010(nNewSize*8);
    const unsigned long long nMapOffset=(pThis->nOffset>>3)&(pThis->nMapSize-1);
    memcpy(ppNew,pThis->ppMap+nMapOffset,(pThis->nMapSize-nMapOffset)*8);
    memcpy(ppNew+pThis->nMapSize-nMapOffset,pThis->ppMap,nMapOffset*8);
    memset(ppNew+pThis->nMapSize,0,(nNewSize-pThis->nMapSize)*8);
    Element_1407B06E0** ppOld=pThis->ppMap;
    IAllocator_415AEB00* pAllocator=sub_0000000140B3AC60();
    pAllocator->pVtbl->Free(pAllocator,ppOld);
    pThis->nOffset&=7;
    pThis->ppMap=ppNew;
    pThis->nMapSize=nNewSize;
}
