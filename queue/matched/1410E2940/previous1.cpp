#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_1410E2940(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// A buffer the free hook gives back.
struct Buffer_1410E2940
{
    void* pData;

    __forceinline ~Buffer_1410E2940()
    {
        if (pData)
        {
            Free_1410E2940(pData);
            pData = nullptr;
        }
    }
};

extern int g_0000000141D38140;   // 0x0000000141D38140
struct sub_0000000140F14C40_Guard;
void sub_000000014093E9A0(sub_0000000140F14C40_Guard* pGuard, void* pMutex);   // 0x000000014093E9A0
// iblis: differs the guard is filled in place and the lock is the event's spin word; the returned guard pointer is not used here
void sub_00000001407E7E40(void* dest, const void* source, long long length);   // 0x00000001407E7E40

struct SpinGuard_1410E2940
{
    long volatile* pLock;

    __forceinline explicit SpinGuard_1410E2940(long volatile* p) { sub_000000014093E9A0(reinterpret_cast<sub_0000000140F14C40_Guard*>(this), (void*)p); }
    __forceinline ~SpinGuard_1410E2940()
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
};
// A bound call: an object and the function to call with it.
struct Delegate_1410E2940
{
    void* pObject;                          // 0x00
    void (*pfnCall)();                      // 0x08
};
struct Event_1410E2940
{
    Delegate_1410E2940* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    int volatile nVersion;                  // 0x14

    __forceinline unsigned int FindLast(void* pObject, void (*pfnCall)()) const
    {
        unsigned int i = nSize;
        while (i)
        {
            const Delegate_1410E2940* p = pData;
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
            sub_00000001407E7E40(pData + nIndex, pData + nNext, (unsigned long long)nTail * sizeof(Delegate_1410E2940));
        nSize = nTail + nIndex;
    }
    __forceinline void Remove(void* pObject, void (*pfnCall)())
    {
        SpinGuard_1410E2940 tGuard(&nLock);
        unsigned int nIndex = FindLast(pObject, pfnCall);
        if (nIndex != g_0000000141D38140)
        {
            Erase(nIndex);
            ++nVersion;
        }
    }
};
extern Event_1410E2940 g_0000000141EBB618;   // 0x0000000141EBB618
// iblis: differs the event itself; the units that declare it char only pass its address

struct Owner_1410E36A0;
void sub_00000001410E36A0(Owner_1410E36A0* pOwner, int nFirst, int nEnd);   // 0x00000001410E36A0
void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
struct sub_00000001410E3410_Object;
void sub_00000001410E3410(sub_00000001410E3410_Object* pObject);   // 0x00000001410E3410
extern const char g_00000001417BD2B8[];   // 0x00000001417BD2B8

struct Object_1410E2940
{
    const void* pVtbl;                      // 0x00
    char pad08[0x10];
    Buffer_1410E2940 tItems;                // 0x18
    int nItems;                             // 0x20
    char pad24[4];
    Buffer_1410E2940 tSecond;               // 0x28
    char pad30[8];
    Buffer_1410E2940 tFirst;                // 0x38

    void sub_00000001410E2940();
};

// 0x00000001410E2940
void Object_1410E2940::sub_00000001410E2940()
{
    pVtbl = g_00000001417BD2B8;
    g_0000000141EBB618.Remove(sub_00000001403264A0(this), reinterpret_cast<void (*)()>(sub_00000001410E3410));
    tFirst.~Buffer_1410E2940();
    tSecond.~Buffer_1410E2940();
    if (tItems.pData)
    {
        sub_00000001410E36A0(reinterpret_cast<Owner_1410E36A0*>(tItems.pData), 0, nItems);
        tItems.~Buffer_1410E2940();
    }
}
