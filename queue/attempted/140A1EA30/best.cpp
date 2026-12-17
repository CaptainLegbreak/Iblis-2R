extern "C" void* memcpy(void*,const void*,unsigned long long);
extern "C" long long _InterlockedOr64(volatile long long*,long long);
#pragma intrinsic(memcpy,_InterlockedOr64)
struct Allocator_140A1EA30 { virtual void Slot0(); virtual void* Allocate(unsigned long long,unsigned long long); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
struct Recipient_140A1EA30 { char pad00[0x28]; long long aSeen[1]; };
struct Queue_140A1EA30 { unsigned int nId; char pad04[4]; Recipient_140A1EA30** ppData; int nCapacity,nCount; char pad18; bool bError; char pad1A[0xE]; Allocator_140A1EA30* pAllocator; };
// non-original: extracted growth operation retains the observed allocation lifetime.
__forceinline void GrowArray(Queue_140A1EA30* pThis) {
        int nCapacity;
        if(pThis->nCapacity==0) nCapacity=4096;
        else nCapacity=(int)((float)pThis->nCapacity*0.5f+(float)pThis->nCapacity);
        pThis->nCapacity=nCapacity;
        Recipient_140A1EA30** ppData=(Recipient_140A1EA30**)pThis->pAllocator->Allocate((long long)nCapacity*8,8);
        if(pThis->ppData && ppData) {
            memcpy(ppData,pThis->ppData,(long long)pThis->nCount*8);
            pThis->pAllocator->Free(pThis->ppData);
        }
        pThis->ppData=ppData;
}
// Marks the recipient once for this queue id, then appends it, growing the pointer array as needed.
// 0x0000000140A1EA30
bool sub_0000000140A1EA30(Queue_140A1EA30* pThis,Recipient_140A1EA30* pRecipient) {
    const long long nId=pThis->nId;
    unsigned long long nWord=nId;
    unsigned int nBit=(unsigned int)nId;
    long long nMask=1;
    nWord>>=6;
    nBit&=63;
    nMask<<=nBit;
    if(!(pRecipient->aSeen[nWord]&nMask)) {
    _InterlockedOr64(&pRecipient->aSeen[nWord],nMask);
    Recipient_140A1EA30** ppData=pThis->ppData;
    if(!ppData || pThis->nCount>=pThis->nCapacity) {
        GrowArray(pThis);
        ppData=pThis->ppData;
        if(!ppData) { pThis->bError=true; return false; }
    }
    ppData[pThis->nCount++]=pRecipient;
    return true;
    }
    return false;
}

