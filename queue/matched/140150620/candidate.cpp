struct IAllocator_415AEB00;
struct AllocatorVtbl_140150620 { void* slots[1]; void* (*Allocate)(IAllocator_415AEB00*,unsigned long long,unsigned long long); void* slots10[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl_140150620* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Element_140150620 { unsigned long long a,b; };
struct Array_140150620 { Element_140150620* pData; unsigned long long nCount; unsigned long long nCapacity:63; unsigned long long bNotOwned:1; };
// Reserves capacity for 16-byte elements, growing by half and retaining ownership of existing storage until copied.
// 0x0000000140150620
void sub_0000000140150620(Array_140150620* pThis,unsigned long long nRequired) {
    if(nRequired>pThis->nCapacity) {
        unsigned long long nCapacity=(pThis->nCapacity>>1)+pThis->nCapacity;
        if(nCapacity<nRequired) nCapacity=nRequired;
        pThis->nCapacity=nCapacity;
        IAllocator_415AEB00* pAlloc=sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*,unsigned long long,unsigned long long)=pAlloc->pVtbl->Allocate;
        Element_140150620* pNew=(Element_140150620*)pfnAlloc(pAlloc,nCapacity*16,16);
        Element_140150620* pDest=pNew;
        for(Element_140150620* pSrc=pThis->pData,*pEnd=pThis->pData+pThis->nCount;pSrc!=pEnd;++pSrc,++pDest) *pDest=*pSrc;
        if(!pThis->bNotOwned) {
            Element_140150620* pOld=pThis->pData;
            IAllocator_415AEB00* pFreeAlloc=sub_0000000140BB4BD0();
            pFreeAlloc->pVtbl->Free(pFreeAlloc,pOld);
        }
        pThis->pData=pNew;
        pThis->bNotOwned=0;
    }
}

