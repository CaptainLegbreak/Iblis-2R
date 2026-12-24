#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_14105E670(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// A buffer the free hook gives back.
struct Buffer_14105E670
{
    void* pData;

    __forceinline ~Buffer_14105E670()
    {
        if (pData)
        {
            Free_14105E670(pData);
            pData = nullptr;
        }
    }
};

extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct sub_0000000140E90910_Guard;
void sub_00000001408CD130(sub_0000000140E90910_Guard* pGuard, void* pMutex);   // 0x00000001408CD130
// iblis: differs the guard is filled in place and the lock is the event's spin word; the returned guard pointer is not used here
void sub_0000000140776D20(void* dest, const void* source, long long length);   // 0x0000000140776D20

struct SpinGuard_14105E670
{
    long volatile* pLock;

    __forceinline explicit SpinGuard_14105E670(long volatile* p) { sub_00000001408CD130(reinterpret_cast<sub_0000000140E90910_Guard*>(this), (void*)p); }
    __forceinline ~SpinGuard_14105E670()
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
};
// A bound call: an object and the function to call with it.
struct Delegate_14105E670
{
    void* pObject;                          // 0x00
    void (*pfnCall)();                      // 0x08
};
struct Event_140F24540
{
    Delegate_14105E670* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    int volatile nVersion;                  // 0x14

    __forceinline unsigned int FindLast(void* pObject, void (*pfnCall)()) const
    {
        unsigned int i = nSize;
        while (i)
        {
            const Delegate_14105E670* p = pData;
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
            sub_0000000140776D20(pData + nIndex, pData + nNext, (unsigned long long)nTail * sizeof(Delegate_14105E670));
        nSize = nTail + nIndex;
    }
    __forceinline void Remove(void* pObject, void (*pfnCall)())
    {
        SpinGuard_14105E670 tGuard(&nLock);
        unsigned int nIndex = FindLast(pObject, pfnCall);
        if (nIndex != g_0000000141C48F60)
        {
            Erase(nIndex);
            ++nVersion;
        }
    }
};
extern Event_140F24540 g_0000000141DCC178;   // 0x0000000141DCC178

struct Owner_14105F3D0;
void sub_000000014105F3D0(Owner_14105F3D0* pOwner, int nFirst, int nEnd);   // 0x000000014105F3D0
void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
struct sub_000000014105F140_Object;
void sub_000000014105F140(sub_000000014105F140_Object* pObject);   // 0x000000014105F140
extern const char g_00000001416CFCD8[];   // 0x00000001416CFCD8

struct Object_14105E670
{
    const void* pVtbl;                      // 0x00
    char pad08[0x10];
    Buffer_14105E670 tItems;                // 0x18
    int nItems;                             // 0x20
    char pad24[4];
    Buffer_14105E670 tSecond;               // 0x28
    char pad30[8];
    Buffer_14105E670 tFirst;                // 0x38

    void sub_000000014105E670();
};

// 0x000000014105E670
void Object_14105E670::sub_000000014105E670()
{
    pVtbl = g_00000001416CFCD8;
    g_0000000141DCC178.Remove(sub_00000001402DCFB0(this), reinterpret_cast<void (*)()>(sub_000000014105F140));
    tFirst.~Buffer_14105E670();
    tSecond.~Buffer_14105E670();
    if (tItems.pData)
    {
        sub_000000014105F3D0(reinterpret_cast<Owner_14105F3D0*>(tItems.pData), 0, nItems);
        tItems.~Buffer_14105E670();
    }
}
