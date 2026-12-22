extern "C" void* memcpy(void*,const void*,unsigned long long);
extern "C" void* memset(void*,int,unsigned long long);
struct IAllocator_415AEB00;
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long,unsigned long long); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Element_140821800 { unsigned long long nValue; };
struct Deque_140821800 { Element_140821800** ppMap; unsigned long long nMapSize,nOffset,nSize; };
inline void* Allocate_140821800(unsigned long long nSize) {
    IAllocator_415AEB00* pAllocator=sub_0000000140BB4BD0();
    return pAllocator->Allocate(nSize,16);
}
// Returns an uninitialized append slot in a deque of 8-byte elements (8 to a block), growing the block map as
// necessary.
// 0x0000000140A49060
Element_140821800* sub_0000000140A49060(Deque_140821800* pThis) {
    if(((pThis->nOffset+pThis->nSize)&7)==0 && pThis->nMapSize<=((pThis->nSize+8)>>3)) {
        unsigned long long nNewSize=pThis->nMapSize;
        if(nNewSize) { const unsigned long long nRequired=nNewSize+1; while(nNewSize<nRequired) nNewSize*=2; }
        else nNewSize=8;
        Element_140821800** ppNew=(Element_140821800**)Allocate_140821800(nNewSize*8);
        const unsigned long long nMapOffset=(pThis->nOffset>>3)&(pThis->nMapSize-1);
        memcpy(ppNew,pThis->ppMap+nMapOffset,(pThis->nMapSize-nMapOffset)*8);
        memcpy(ppNew+pThis->nMapSize-nMapOffset,pThis->ppMap,nMapOffset*8);
        memset(ppNew+pThis->nMapSize,0,(nNewSize-pThis->nMapSize)*8);
        Element_140821800** ppOld=pThis->ppMap;
        IAllocator_415AEB00* pAllocator=sub_0000000140BB4BD0();
        pAllocator->Free(ppOld);
        pThis->nOffset&=7;
        pThis->ppMap=ppNew;
        pThis->nMapSize=nNewSize;
    }
    const unsigned long long nPosition=pThis->nOffset+pThis->nSize++;
    const unsigned long long nBlock=(nPosition>>3)&(pThis->nMapSize-1);
    if(!pThis->ppMap[nBlock]) pThis->ppMap[nBlock]=(Element_140821800*)Allocate_140821800(0x40);
    return &pThis->ppMap[nBlock][nPosition&7];
}
