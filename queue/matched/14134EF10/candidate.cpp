#include <intrin.h>
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
extern const char g_00000001417FA730[];   // 0x00000001417FA730
extern const char g_00000001417FA7F0[];   // 0x00000001417FA7F0
extern const char g_00000001417388B0[];   // 0x00000001417388B0

struct Shared_14134D7B0 { virtual void Slot0(); virtual void Slot1(); virtual void ReleaseValue(); virtual void ReleaseControl(); long nRefs, nWeak; };

struct Handler_14134EF10
{
    virtual void Destroy(int nFlags);
};
struct Function_14134EF10
{
    unsigned long long nWord;

    __forceinline void Clear()
    {
        Handler_14134EF10* p = (*reinterpret_cast<const unsigned char*>(&nWord) & 1) ? reinterpret_cast<Handler_14134EF10*>(nWord & ~1ULL) : reinterpret_cast<Handler_14134EF10*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct String_14134EF10
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    __forceinline ~String_14134EF10()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Object_14134EF10
{
    const void* pVtbl;                      // 0x00
    const void* pVtbl2;                     // 0x08
    char pad10[0xD0];
    String_14134EF10 tName;                 // 0xE0
};

// 0x000000014134EF10
void sub_000000014134EF10(char* pThis)
{
    Object_14134EF10* pObject = reinterpret_cast<Object_14134EF10*>(pThis);
    pObject->pVtbl = g_00000001417FA730;
    pObject->pVtbl2 = g_00000001417FA7F0;
    pObject->tName.~String_14134EF10();
    if (*(long long*)(pThis + 0xD0) >= 0) {
        void* pData = *(void**)(pThis + 0xC0);
        sub_0000000140BB4BD0()->Free(pData);
        *(void**)(pThis + 0xC0) = nullptr;
    }
    Shared_14134D7B0* pShared = *(Shared_14134D7B0**)(pThis + 0xB8);
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1) {
        pShared->ReleaseValue();
        if (_InterlockedExchangeAdd(&pShared->nWeak, -1) == 1)
            pShared->ReleaseControl();
    }
    if (*(long long*)(pThis + 0x98) >= 0) {
        void* pData = *(void**)(pThis + 0x88);
        sub_0000000140BB4BD0()->Free(pData);
    }
    reinterpret_cast<Function_14134EF10*>(pThis + 0x48)->Clear();
    reinterpret_cast<Function_14134EF10*>(pThis + 0x20)->Clear();
    Shared_14134D7B0* pWeak = *(Shared_14134D7B0**)(pThis + 0x18);
    if (pWeak) {
        long nWeak = _InterlockedExchangeAdd(&pWeak->nWeak, -1);
        nWeak -= 1;
        if (!nWeak)
            pWeak->ReleaseControl();
    }
    *(const void**)(pThis + 8) = g_00000001417388B0;
}
