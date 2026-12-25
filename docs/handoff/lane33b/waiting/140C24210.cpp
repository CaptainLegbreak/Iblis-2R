#include <intrin.h>
struct RefCount_1400666A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma function(memcpy)
struct Array_1400E8220
{
    char* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
};
void sub_0000000140121390(Array_1400E8220* pArray, unsigned long long nSize);   // 0x0000000140121390
extern void* const g_00000001416A60F0[];   // 0x00000001416A60F0
struct SharedArray_140C24210
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
    Array_1400E8220 tArray;                 // 0x10
};
struct ArrayPtr_140C24210
{
    Array_1400E8220* p;                     // 0x00
    RefCount_1400666A0* pRefCount;          // 0x08

    ArrayPtr_140C24210() : p(nullptr), pRefCount(nullptr) {}
    ~ArrayPtr_140C24210()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_1400666A0* pRef = pRefCount;
            pRef->Destroy();
            const long nWeaks = _InterlockedExchangeAdd(&pRef->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
    Array_1400E8220* Make()
    {
        SharedArray_140C24210* pNew = static_cast<SharedArray_140C24210*>(GetAllocator()->Alloc(sizeof(SharedArray_140C24210), 0x10));
        if (pNew)
        {
            pNew->nUses = 1;
            pNew->pVtbl = g_00000001416A60F0;
            pNew->tArray.pData = nullptr;
            pNew->tArray.nCount = 0;
            pNew->tArray.nCapacity = 0;
            pNew->nWeaks = 1;
        }
        else
            pNew = nullptr;
        pRefCount = reinterpret_cast<RefCount_1400666A0*>(pNew);
        Array_1400E8220* pArray = &pNew->tArray;
        p = pArray;
        return pArray;
    }
};
struct Block_140C24210
{
    char pad00[8];
    const char* pData;                      // 0x08
    unsigned long long nSize;               // 0x10
};
struct Entry_140C24210
{
    char aKey[0xB8];                        // 0x00
    char aResult[0x10];                     // 0xB8
    bool bFlag;                             // 0xC8
};
struct Request_140C24210
{
    char pad00[8];
    Entry_140C24210 tEntry;                 // 0x08
};
void sub_0000000140C233F0(void* pUnread, const void* pKey, const ArrayPtr_140C24210* pArray);   // 0x0000000140C233F0
void sub_0000000140C20E50(const ArrayPtr_140C24210* pArray, void* pResult, void* pUnread, bool bFlag);   // 0x0000000140C20E50

// Keeps what was loaded under the request's key and hands it on; without data the result is told that it failed.
// 0x0000000140C24210
void sub_0000000140C24210(Request_140C24210* pThis, Block_140C24210** ppBlock, const int* pState)
{
    Entry_140C24210* pEntry = &pThis->tEntry;
    ArrayPtr_140C24210 tArray;
    if (*pState == 3)
    {
        const char* pData = (*ppBlock)->pData;
        const unsigned long long nSize = (*ppBlock)->nSize;
        Array_1400E8220* pArray = tArray.Make();
        sub_0000000140121390(pArray, nSize);
        memcpy(pArray->pData, pData, nSize);
        sub_0000000140C233F0(nullptr, pEntry->aKey, &tArray);
    }
    sub_0000000140C20E50(&tArray, pEntry->aResult, nullptr, pEntry->bFlag);
}
