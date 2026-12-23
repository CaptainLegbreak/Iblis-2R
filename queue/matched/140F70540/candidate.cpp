extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Releasable_140F70540
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;   // 0x08
};

void sub_00000001407ECCF0(void* pThis);   // 0x00000001407ECCF0

extern const char g_00000001417B1788[];   // 0x00000001417B1788
extern const char g_00000001417560E8[];   // 0x00000001417560E8

inline void ReleaseShared_140F70540(Shared_0000000140614050* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
}

// A small-buffer array: its elements follow the header, or live on the heap when the count's top bit is set.
struct Array_00000001407FD010
{
    unsigned int nHeader;                       // 0x00
    void* pHeap;                                // 0x08

    void* Data()
    {
        return (int)nHeader < 0 ? pHeap : (void*)(((unsigned long long)this + 0xF) & ~7ull);
    }
};
struct Slot_1407EE620;
void sub_00000001407EE620(Slot_1407EE620* pData, int nFirst, int nCount);   // 0x00000001407EE620
void sub_00000001407ECC80(Array_00000001407FD010* pArray);   // 0x00000001407ECC80
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0

inline void DestroyArray_140F70540(Array_00000001407FD010* pArray)
{
    if (pArray->Data())
    {
        unsigned int nCount = pArray->nHeader & 0x7FFFFFFF;
        sub_00000001407EE620((Slot_1407EE620*)pArray->Data(), 0, nCount);
    }
    sub_00000001407ECC80(pArray);
}

struct Object_140F70540
{
    void** volatile pVtbl;                      // 0x000
    char pad008[0x018 - 0x008];
    char aBase18[0x050 - 0x018];                // 0x018
    Shared_0000000140614050* pFirst;            // 0x050
    Array_00000001407FD010 tArray;              // 0x058
    char pad068[0x0A8 - 0x068];
    Releasable_140F70540* pRef;                 // 0x0A8
    Shared_0000000140614050* volatile pLast;    // 0x0B0, volatile keeps the vtable store ahead of the member release
};

// Destructor: releases the shared members at 0xB0 and 0xA8, the array and the shared member at 0x50, resets the vtable and runs the base destructor.
// 0x0000000140F70540
void sub_0000000140F70540(Object_140F70540* pThis)
{
    pThis->pVtbl = (void**)g_00000001417B1788;
    ReleaseShared_140F70540(pThis->pLast);
    Releasable_140F70540* pRef = pThis->pRef;
    if (pRef && _InterlockedExchangeAdd(&pRef->nRefs, -1) == 1)
        pRef->Release();
    DestroyArray_140F70540(&pThis->tArray);
    ReleaseShared_140F70540(pThis->pFirst);
    pThis->pVtbl = (void**)((char*)g_00000001417560E8);
    sub_00000001407ECCF0(pThis->aBase18);
}
