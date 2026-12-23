#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140F5B5E0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// A buffer the free hook gives back.
struct Buffer_140F5B5E0
{
    void* pData;

    __forceinline ~Buffer_140F5B5E0()
    {
        if (pData)
        {
            Free_140F5B5E0(pData);
            pData = nullptr;
        }
    }
};

extern int g_0000000141D38140;   // 0x0000000141D38140
struct sub_0000000140F14C40_Guard;
void sub_000000014093E9A0(sub_0000000140F14C40_Guard* pGuard, void* pMutex);   // 0x000000014093E9A0
// iblis: differs the guard is filled in place and the lock is the event's spin word; the returned guard pointer is not used here
void sub_00000001407E7E40(void* dest, const void* source, long long length);   // 0x00000001407E7E40

struct SpinGuard_140F5B5E0
{
    long volatile* pLock;

    __forceinline explicit SpinGuard_140F5B5E0(long volatile* p) { sub_000000014093E9A0(reinterpret_cast<sub_0000000140F14C40_Guard*>(this), (void*)p); }
    __forceinline ~SpinGuard_140F5B5E0()
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
};
// A bound call: an object and the function to call with it.
struct Delegate_140F5B5E0
{
    void* pObject;                          // 0x00
    void (*pfnCall)();                      // 0x08
};
struct Event_140FA8870
{
    Delegate_140F5B5E0* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    int volatile nVersion;                  // 0x14

    __forceinline unsigned int FindLast(void* pObject, void (*pfnCall)()) const
    {
        unsigned int i = nSize;
        while (i)
        {
            const Delegate_140F5B5E0* p = pData;
            --i;
            if (p[i].pObject == pObject && p[i].pfnCall == pfnCall)
                return i;
        }
        return g_0000000141D38140;
    }
    __forceinline void Erase(unsigned int nIndex)
    {
        unsigned int nNext = nIndex + 1;
        unsigned int nTail = nSize - nNext;
        if (nTail != 0)
            sub_00000001407E7E40(pData + nIndex, pData + nNext, (unsigned long long)nTail * sizeof(Delegate_140F5B5E0));
        nSize = nTail + nIndex;
    }
    __forceinline void Remove(void* pObject, void (*pfnCall)())
    {
        SpinGuard_140F5B5E0 tGuard(&nLock);
        unsigned int nIndex = FindLast(pObject, pfnCall);
        if (nIndex != g_0000000141D38140)
        {
            Erase(nIndex);
            ++nVersion;
        }
    }
};
extern Event_140FA8870 g_0000000141EBB618;   // 0x0000000141EBB618

struct Owner_F5B7C0;
void sub_0000000140F5B840(Owner_F5B7C0* pOwner);   // 0x0000000140F5B840
void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
void sub_0000000140F5BEE0(void* pMember);   // 0x0000000140F5BEE0
struct RefArray_1407E9A20;
void sub_00000001407E9A20(RefArray_1407E9A20* pArray);   // 0x00000001407E9A20
struct SmallArray_00000001407ECC80;
void sub_00000001407ECCF0(SmallArray_00000001407ECC80* pArray);   // 0x00000001407ECCF0
// iblis: differs the definition has a second, unused argument; the original leaves its register alone here
extern void* g_00000001417B08B8[];   // 0x00000001417B08B8
extern const char g_00000001417560E8[];   // 0x00000001417560E8

// An array of counted references.
struct Refs_140F5B5E0
{
    void* pData;
    int nCount;
    int nCapacity;

    __forceinline ~Refs_140F5B5E0() { sub_00000001407E9A20(reinterpret_cast<RefArray_1407E9A20*>(this)); }
};

struct Object_140F5B5E0
{
    const void* pVtbl;                      // 0x00
    char pad08[0x10];
    char aBase[0x38];                       // 0x18
    Refs_140F5B5E0 aRefs[2];                // 0x50
    void* pMember;                          // 0x70
    Buffer_140F5B5E0 t78;                   // 0x78
    char pad80[8];
    Buffer_140F5B5E0 t88;                   // 0x88
    char pad90[8];
    Buffer_140F5B5E0 t98;                   // 0x98
    char padA0[8];
    Buffer_140F5B5E0 tA8;                   // 0xA8
    char padB0[8];
    Buffer_140F5B5E0 tB8;                   // 0xB8

    void sub_0000000140F5B5E0();
};

// 0x0000000140F5B5E0
void Object_140F5B5E0::sub_0000000140F5B5E0()
{
    pVtbl = g_00000001417B08B8;
    if (pMember)
        sub_0000000140F5BEE0(pMember);
    g_0000000141EBB618.Remove(sub_00000001403264A0(this), reinterpret_cast<void (*)()>(sub_0000000140F5B840));
    tB8.~Buffer_140F5B5E0();
    tA8.~Buffer_140F5B5E0();
    t98.~Buffer_140F5B5E0();
    t88.~Buffer_140F5B5E0();
    t78.~Buffer_140F5B5E0();
    aRefs[1].~Refs_140F5B5E0();
    aRefs[0].~Refs_140F5B5E0();
    pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(reinterpret_cast<SmallArray_00000001407ECC80*>(aBase));
}
