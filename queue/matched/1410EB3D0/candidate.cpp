#include <cstring>

#pragma intrinsic(memcpy,memset)
struct IAllocator_415AEB00;
struct AllocatorVtbl_140089FD0 { void* slot0; void* (*Allocate)(IAllocator_415AEB00*,unsigned long long,unsigned long long); void* slots10[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl_140089FD0* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Element_1410EB3D0 { unsigned long long nValue[4]; };
struct Deque_1410EB3D0 { Element_1410EB3D0** ppMap; unsigned long long nMapSize,nOffset,nSize; };
inline void* Allocate_1410EB3D0(unsigned long long nSize) {
    IAllocator_415AEB00* pAllocator=sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*,unsigned long long,unsigned long long)=pAllocator->pVtbl->Allocate;
    return pfnAlloc(pAllocator,nSize,16);
}
// Returns an uninitialized append slot in a deque of 32-byte elements (8 to a block), growing the block map as
// necessary.
// 0x00000001410EB3D0
Element_1410EB3D0* sub_00000001410EB3D0(Deque_1410EB3D0* pThis) {
    if(((pThis->nOffset+pThis->nSize)&7)==0 && pThis->nMapSize<=((pThis->nSize+8)>>3)) {
        unsigned long long nNewSize=pThis->nMapSize;
        if(nNewSize) { const unsigned long long nRequired=nNewSize+1; while(nNewSize<nRequired) nNewSize*=2; }
        else nNewSize=8;
        Element_1410EB3D0** ppNew=(Element_1410EB3D0**)Allocate_1410EB3D0(nNewSize*8);
        const unsigned long long nMapOffset=(pThis->nOffset>>3)&(pThis->nMapSize-1);
        memcpy(ppNew,pThis->ppMap+nMapOffset,(pThis->nMapSize-nMapOffset)*8);
        memcpy(ppNew+pThis->nMapSize-nMapOffset,pThis->ppMap,nMapOffset*8);
        memset(ppNew+pThis->nMapSize,0,(nNewSize-pThis->nMapSize)*8);
        Element_1410EB3D0** ppOld=pThis->ppMap;
        IAllocator_415AEB00* pAllocator=sub_0000000140B3AC60();
        pAllocator->pVtbl->Free(pAllocator,ppOld);
        pThis->nOffset&=7;
        pThis->ppMap=ppNew;
        pThis->nMapSize=nNewSize;
    }
    const unsigned long long nPosition=pThis->nOffset+pThis->nSize++;
    const unsigned long long nBlock=(nPosition>>3)&(pThis->nMapSize-1);
    if(!pThis->ppMap[nBlock]) pThis->ppMap[nBlock]=(Element_1410EB3D0*)Allocate_1410EB3D0(sizeof(Element_1410EB3D0) * 8);
    return &pThis->ppMap[nBlock][nPosition&7];
}
