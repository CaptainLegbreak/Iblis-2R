#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140ED72B0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// A buffer the free hook gives back.
struct Buffer_140ED72B0
{
    void* pData;

    __forceinline ~Buffer_140ED72B0()
    {
        if (pData)
        {
            Free_140ED72B0(pData);
            pData = nullptr;
        }
    }
};

extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct sub_0000000140E90910_Guard;
void sub_00000001408CD130(sub_0000000140E90910_Guard* pGuard, void* pMutex);   // 0x00000001408CD130
// iblis: differs the guard is filled in place and the lock is the event's spin word; the returned guard pointer is not used here
void sub_0000000140776D20(void* dest, const void* source, long long length);   // 0x0000000140776D20

struct SpinGuard_140ED72B0
{
    long volatile* pLock;

    __forceinline explicit SpinGuard_140ED72B0(long volatile* p) { sub_00000001408CD130(reinterpret_cast<sub_0000000140E90910_Guard*>(this), (void*)p); }
    __forceinline ~SpinGuard_140ED72B0()
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
};
// A bound call: an object and the function to call with it.
struct Delegate_140ED72B0
{
    void* pObject;                          // 0x00
    void (*pfnCall)();                      // 0x08
};
struct Event_140F24540
{
    Delegate_140ED72B0* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    int volatile nVersion;                  // 0x14

    __forceinline unsigned int FindLast(void* pObject, void (*pfnCall)()) const
    {
        unsigned int i = nSize;
        while (i)
        {
            const Delegate_140ED72B0* p = pData;
            --i;
            if (p[i].pObject == pObject && p[i].pfnCall == pfnCall)
                return i;
        }
        return g_0000000141C48F60;
    }
    __forceinline void Erase(unsigned int nIndex)
    {
        unsigned int nNext = nIndex + 1;
        unsigned int nTail = nSize - nNext;
        if (nTail != 0)
            sub_0000000140776D20(pData + nIndex, pData + nNext, (unsigned long long)nTail * sizeof(Delegate_140ED72B0));
        nSize = nTail + nIndex;
    }
    __forceinline void Remove(void* pObject, void (*pfnCall)())
    {
        SpinGuard_140ED72B0 tGuard(&nLock);
        unsigned int nIndex = FindLast(pObject, pfnCall);
        if (nIndex != g_0000000141C48F60)
        {
            Erase(nIndex);
            ++nVersion;
        }
    }
};
extern Event_140F24540 g_0000000141DCC178;   // 0x0000000141DCC178

struct Owner_F5B7C0;
void sub_0000000140ED7510(Owner_F5B7C0* pOwner);   // 0x0000000140ED7510
void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
void sub_0000000140ED7BB0(void* pMember);   // 0x0000000140ED7BB0
struct RefArray_140778900;
void sub_0000000140778900(RefArray_140778900* pArray);   // 0x0000000140778900
struct SmallArray_000000014077BB60;
void sub_000000014077BBD0(SmallArray_000000014077BB60* pArray);   // 0x000000014077BBD0
// iblis: differs the definition has a second, unused argument; the original leaves its register alone here
extern void* g_00000001416C32C0[];   // 0x00000001416C32C0
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0

// An array of counted references.
struct Refs_140ED72B0
{
    void* pData;
    int nCount;
    int nCapacity;

    __forceinline ~Refs_140ED72B0() { sub_0000000140778900(reinterpret_cast<RefArray_140778900*>(this)); }
};

struct Object_140ED72B0
{
    const void* pVtbl;                      // 0x00
    char pad08[0x10];
    char aBase[0x38];                       // 0x18
    Refs_140ED72B0 aRefs[2];                // 0x50
    void* pMember;                          // 0x70
    Buffer_140ED72B0 t78;                   // 0x78
    char pad80[8];
    Buffer_140ED72B0 t88;                   // 0x88
    char pad90[8];
    Buffer_140ED72B0 t98;                   // 0x98
    char padA0[8];
    Buffer_140ED72B0 tA8;                   // 0xA8
    char padB0[8];
    Buffer_140ED72B0 tB8;                   // 0xB8

    void sub_0000000140ED72B0();
};

// 0x0000000140ED72B0
void Object_140ED72B0::sub_0000000140ED72B0()
{
    pVtbl = g_00000001416C32C0;
    if (pMember)
        sub_0000000140ED7BB0(pMember);
    g_0000000141DCC178.Remove(sub_00000001402DCFB0(this), reinterpret_cast<void (*)()>(sub_0000000140ED7510));
    tB8.~Buffer_140ED72B0();
    tA8.~Buffer_140ED72B0();
    t98.~Buffer_140ED72B0();
    t88.~Buffer_140ED72B0();
    t78.~Buffer_140ED72B0();
    aRefs[1].~Refs_140ED72B0();
    aRefs[0].~Refs_140ED72B0();
    pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(reinterpret_cast<SmallArray_000000014077BB60*>(aBase));
}
