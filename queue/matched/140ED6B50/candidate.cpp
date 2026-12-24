struct Array_000000014078BEF0
{
    unsigned int nHeader;   // count, top bit set when the elements are on the heap
    void* pHeap;   // 0x08

    void* Data()
    {
        return (int)nHeader < 0 ? pHeap : (void*)(((unsigned long long)this + 0xF) & ~7ull);
    }
};

struct Slot_14077D500;
void sub_000000014077D500(Slot_14077D500* pData, int nFirst, int nCount);   // 0x000000014077D500
void sub_000000014077BB60(Array_000000014078BEF0* pArray);   // 0x000000014077BB60
// iblis: differs the same small-buffer array, seen through the header view that 0x14078BEF0 also uses

inline void DestroyArray_140ED6B50(Array_000000014078BEF0* pThis)
{
    if (pThis->Data())
    {
        unsigned int nCount = pThis->nHeader & 0x7FFFFFFF;
        sub_000000014077D500((Slot_14077D500*)pThis->Data(), 0, nCount);
    }
    sub_000000014077BB60(pThis);
}


extern const char g_00000001416C32F0[];   // 0x00000001416C32F0
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0

void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};
inline void ReleaseShared_140ED6B50(Shared_00000001405A5060* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
}

struct RefObject_140ED6B50
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;                    // 0x08
};

struct Object_140ED6B50
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x18 - 0x08];
    char aMember[0x50 - 0x18];              // 0x18
    Shared_00000001405A5060* pShared;       // 0x50
    char unk0x58[0x60 - 0x58];
    Array_000000014078BEF0 tFirst;          // 0x60
    char unk0x70[0xB0 - 0x70];
    Array_000000014078BEF0 tSecond;         // 0xB0
    char unk0xC0[0x108 - 0xC0];
    RefObject_140ED6B50* pRef;              // 0x108
};

// Destructor: releases the object at 0x108, destroys both small-buffer arrays, drops the shared object at 0x50, then falls back to the base, which destroys the member at 0x18.
// 0x0000000140ED6B50
void sub_0000000140ED6B50(Object_140ED6B50* pThis)
{
    pThis->pVtbl = g_00000001416C32F0;
    RefObject_140ED6B50* pRef = pThis->pRef;
    if (pRef && _InterlockedExchangeAdd(&pRef->nRefs, -1) == 1)
        pRef->Release();
    DestroyArray_140ED6B50(&pThis->tSecond);
    DestroyArray_140ED6B50(&pThis->tFirst);
    ReleaseShared_140ED6B50(pThis->pShared);
    pThis->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(pThis->aMember);
}
