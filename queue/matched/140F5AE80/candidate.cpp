struct Array_00000001407FD010
{
    unsigned int nHeader;   // count, top bit set when the elements are on the heap
    void* pHeap;   // 0x08

    void* Data()
    {
        return (int)nHeader < 0 ? pHeap : (void*)(((unsigned long long)this + 0xF) & ~7ull);
    }
};

struct Slot_1407EE620;
void sub_00000001407EE620(Slot_1407EE620* pData, int nFirst, int nCount);   // 0x00000001407EE620
void sub_00000001407ECC80(Array_00000001407FD010* pArray);   // 0x00000001407ECC80
// iblis: differs the same small-buffer array, seen through the header view that 0x1407FD010 also uses

inline void DestroyArray_140F5AE80(Array_00000001407FD010* pThis)
{
    if (pThis->Data())
    {
        unsigned int nCount = pThis->nHeader & 0x7FFFFFFF;
        sub_00000001407EE620((Slot_1407EE620*)pThis->Data(), 0, nCount);
    }
    sub_00000001407ECC80(pThis);
}


extern const char g_00000001417B08E8[];   // 0x00000001417B08E8
extern const char g_00000001417560E8[];   // 0x00000001417560E8

void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0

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
inline void ReleaseShared_140F5AE80(Shared_0000000140614050* pShared)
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

struct RefObject_140F5AE80
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;                    // 0x08
};

struct Object_140F5AE80
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x18 - 0x08];
    char aMember[0x50 - 0x18];              // 0x18
    Shared_0000000140614050* pShared;       // 0x50
    char unk0x58[0x60 - 0x58];
    Array_00000001407FD010 tFirst;          // 0x60
    char unk0x70[0xB0 - 0x70];
    Array_00000001407FD010 tSecond;         // 0xB0
    char unk0xC0[0x108 - 0xC0];
    RefObject_140F5AE80* pRef;              // 0x108
};

// Destructor: releases the object at 0x108, destroys both small-buffer arrays, drops the shared object at 0x50, then falls back to the base, which destroys the member at 0x18.
// 0x0000000140F5AE80
void sub_0000000140F5AE80(Object_140F5AE80* pThis)
{
    pThis->pVtbl = g_00000001417B08E8;
    RefObject_140F5AE80* pRef = pThis->pRef;
    if (pRef && _InterlockedExchangeAdd(&pRef->nRefs, -1) == 1)
        pRef->Release();
    DestroyArray_140F5AE80(&pThis->tSecond);
    DestroyArray_140F5AE80(&pThis->tFirst);
    ReleaseShared_140F5AE80(pThis->pShared);
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pThis->aMember);
}
