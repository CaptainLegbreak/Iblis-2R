struct IAllocator_415AEB00;
struct AllocatorVtbl_1400AD4E0 { void* slots[1]; void* (*Allocate)(IAllocator_415AEB00*,unsigned long long,unsigned long long); void* slots10[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl_1400AD4E0* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Element_1400AD4E0 { unsigned int a; };
struct Array_00000001400AD110 { Element_1400AD4E0* pData; unsigned long long nCount; unsigned long long nCapacity:63; unsigned long long bNotOwned:1; };
// Reserves capacity for 4-byte elements, growing by half and retaining ownership of existing storage until copied.
// 0x00000001400AD4E0
void sub_00000001400AD4E0(Array_00000001400AD110* pThis,unsigned long long nRequired) {
    if(nRequired>pThis->nCapacity) {
        unsigned long long nCapacity=(pThis->nCapacity>>1)+pThis->nCapacity;
        if(nCapacity<nRequired) nCapacity=nRequired;
        pThis->nCapacity=nCapacity;
        IAllocator_415AEB00* pAlloc=sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*,unsigned long long,unsigned long long)=pAlloc->pVtbl->Allocate;
        Element_1400AD4E0* pNew=(Element_1400AD4E0*)pfnAlloc(pAlloc,nCapacity*4,16);
        Element_1400AD4E0* pDest=pNew;
        for(Element_1400AD4E0* pSrc=pThis->pData,*pEnd=pThis->pData+pThis->nCount;pSrc!=pEnd;++pSrc,++pDest) *pDest=*pSrc;
        if(!pThis->bNotOwned) {
            Element_1400AD4E0* pOld=pThis->pData;
            IAllocator_415AEB00* pFreeAlloc=sub_0000000140BB4BD0();
            pFreeAlloc->pVtbl->Free(pFreeAlloc,pOld);
        }
        pThis->pData=pNew;
        pThis->bNotOwned=0;
    }
}

