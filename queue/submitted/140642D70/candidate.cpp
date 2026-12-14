extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma function(memcpy)
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A blob whose first three words are offsets from its own start until it is loaded.
struct Blob_0000000140642D70
{
    unsigned long long nFirst;    // 0x00
    unsigned long long nSecond;   // 0x08
    unsigned long long nThird;    // 0x10
};

struct Loader_0000000140642D70
{
    unsigned char pad00[0xC8];
    volatile char nState;                 // 0xC8
    unsigned char padC9[0xD0 - 0xC9];
    Blob_0000000140642D70* pBlob;         // 0xD0
    Blob_0000000140642D70* pStorage;      // 0xD8
};

// Copies a loaded blob into owned storage, turns its offsets into pointers and marks it ready.
// 0x0000000140642D70
void sub_0000000140642D70(Loader_0000000140642D70* pThis, const void* pSource, unsigned long long nSize)
{
    pThis->pStorage = (Blob_0000000140642D70*)sub_0000000140BB4BD0()->Alloc(nSize, 0x10);
    memcpy(pThis->pStorage, pSource, nSize);
    Blob_0000000140642D70* pBlob = pThis->pStorage;
    pBlob->nFirst += (unsigned long long)pBlob;
    pBlob->nThird += (unsigned long long)pBlob;
    pBlob->nSecond += (unsigned long long)pBlob;
    pThis->pBlob = pThis->pStorage;
    _InterlockedExchange8(&pThis->nState, 4);
}
