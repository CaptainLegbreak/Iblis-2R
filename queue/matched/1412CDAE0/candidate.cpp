#include <intrin.h>
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
extern const char g_000000014170D508[];   // 0x000000014170D508
extern const char g_000000014170D5C8[];   // 0x000000014170D5C8
extern const char g_000000014164BCD0[];   // 0x000000014164BCD0

struct Shared_1412C6240 { virtual void Slot0(); virtual void Slot1(); virtual void ReleaseValue(); virtual void ReleaseControl(); long nRefs, nWeak; };

struct Handler_1412CDAE0
{
    virtual void Destroy(int nFlags);
};
struct Function_1412CDAE0
{
    unsigned long long nWord;

    __forceinline void Clear()
    {
        Handler_1412CDAE0* p = (*reinterpret_cast<const unsigned char*>(&nWord) & 1) ? reinterpret_cast<Handler_1412CDAE0*>(nWord & ~1ULL) : reinterpret_cast<Handler_1412CDAE0*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct String_1412CDAE0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    __forceinline ~String_1412CDAE0()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Object_1412CDAE0
{
    const void* pVtbl;                      // 0x00
    const void* pVtbl2;                     // 0x08
    char pad10[0xD0];
    String_1412CDAE0 tName;                 // 0xE0
};

// 0x00000001412CDAE0
void sub_00000001412CDAE0(char* pThis)
{
    Object_1412CDAE0* pObject = reinterpret_cast<Object_1412CDAE0*>(pThis);
    pObject->pVtbl = g_000000014170D508;
    pObject->pVtbl2 = g_000000014170D5C8;
    pObject->tName.~String_1412CDAE0();
    if (*(long long*)(pThis + 0xD0) >= 0) {
        void* pData = *(void**)(pThis + 0xC0);
        sub_0000000140B3AC60()->Free(pData);
        *(void**)(pThis + 0xC0) = nullptr;
    }
    Shared_1412C6240* pShared = *(Shared_1412C6240**)(pThis + 0xB8);
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1) {
        pShared->ReleaseValue();
        if (_InterlockedExchangeAdd(&pShared->nWeak, -1) == 1)
            pShared->ReleaseControl();
    }
    if (*(long long*)(pThis + 0x98) >= 0) {
        void* pData = *(void**)(pThis + 0x88);
        sub_0000000140B3AC60()->Free(pData);
    }
    reinterpret_cast<Function_1412CDAE0*>(pThis + 0x48)->Clear();
    reinterpret_cast<Function_1412CDAE0*>(pThis + 0x20)->Clear();
    Shared_1412C6240* pWeak = *(Shared_1412C6240**)(pThis + 0x18);
    if (pWeak) {
        long nWeak = _InterlockedExchangeAdd(&pWeak->nWeak, -1);
        nWeak -= 1;
        if (!nWeak)
            pWeak->ReleaseControl();
    }
    *(const void**)(pThis + 8) = g_000000014164BCD0;
}
