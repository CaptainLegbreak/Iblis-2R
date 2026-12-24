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

struct Releasable_140EEC210
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;   // 0x08
};

void sub_000000014077BBD0(void* pThis);   // 0x000000014077BBD0

extern const char g_00000001416C4128[];   // 0x00000001416C4128
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0

inline void ReleaseShared_140EEC210(Shared_00000001405A5060* pShared)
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

// A small-buffer array: its elements follow the header, or live on the heap when the count's top bit is set.
struct Array_000000014078BEF0
{
    unsigned int nHeader;                       // 0x00
    void* pHeap;                                // 0x08

    void* Data()
    {
        return (int)nHeader < 0 ? pHeap : (void*)(((unsigned long long)this + 0xF) & ~7ull);
    }
};
struct Slot_14077D500;
void sub_000000014077D500(Slot_14077D500* pData, int nFirst, int nCount);   // 0x000000014077D500
void sub_000000014077BB60(Array_000000014078BEF0* pArray);   // 0x000000014077BB60
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0

inline void DestroyArray_140EEC210(Array_000000014078BEF0* pArray)
{
    if (pArray->Data())
    {
        unsigned int nCount = pArray->nHeader & 0x7FFFFFFF;
        sub_000000014077D500((Slot_14077D500*)pArray->Data(), 0, nCount);
    }
    sub_000000014077BB60(pArray);
}

struct Object_140EEC210
{
    void** volatile pVtbl;                      // 0x000
    char pad008[0x018 - 0x008];
    char aBase18[0x050 - 0x018];                // 0x018
    Shared_00000001405A5060* pFirst;            // 0x050
    Array_000000014078BEF0 tArray;              // 0x058
    char pad068[0x0A8 - 0x068];
    Releasable_140EEC210* pRef;                 // 0x0A8
    Shared_00000001405A5060* volatile pLast;    // 0x0B0, volatile keeps the vtable store ahead of the member release
};

// Destructor: releases the shared members at 0xB0 and 0xA8, the array and the shared member at 0x50, resets the vtable and runs the base destructor.
// 0x0000000140EEC210
void sub_0000000140EEC210(Object_140EEC210* pThis)
{
    pThis->pVtbl = (void**)g_00000001416C4128;
    ReleaseShared_140EEC210(pThis->pLast);
    Releasable_140EEC210* pRef = pThis->pRef;
    if (pRef && _InterlockedExchangeAdd(&pRef->nRefs, -1) == 1)
        pRef->Release();
    DestroyArray_140EEC210(&pThis->tArray);
    ReleaseShared_140EEC210(pThis->pFirst);
    pThis->pVtbl = (void**)((char*)g_0000000141668FC0);
    sub_000000014077BBD0(pThis->aBase18);
}
