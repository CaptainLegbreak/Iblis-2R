#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140ECD3B0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// A buffer the free hook gives back.
struct Buffer_140ECD3B0
{
    void* pData;

    __forceinline ~Buffer_140ECD3B0()
    {
        if (pData)
        {
            Free_140ECD3B0(pData);
            pData = nullptr;
        }
    }
};

extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct sub_0000000140E90910_Guard;
void sub_00000001408CD130(sub_0000000140E90910_Guard* pGuard, void* pMutex);   // 0x00000001408CD130
// iblis: differs the guard is filled in place and the lock is the event's spin word; the returned guard pointer is not used here
void sub_0000000140776D20(void* dest, const void* source, long long length);   // 0x0000000140776D20

struct SpinGuard_140ECD3B0
{
    long volatile* pLock;

    __forceinline explicit SpinGuard_140ECD3B0(long volatile* p) { sub_00000001408CD130(reinterpret_cast<sub_0000000140E90910_Guard*>(this), (void*)p); }
    __forceinline ~SpinGuard_140ECD3B0()
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
};
// A bound call: an object and the function to call with it.
struct Delegate_140ECD3B0
{
    void* pObject;                          // 0x00
    void (*pfnCall)();                      // 0x08
};
struct Event_140F24540
{
    Delegate_140ECD3B0* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    int volatile nVersion;                  // 0x14

    __forceinline unsigned int FindLast(void* pObject, void (*pfnCall)()) const
    {
        unsigned int i = nSize;
        while (i)
        {
            const Delegate_140ECD3B0* p = pData;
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
            sub_0000000140776D20(pData + nIndex, pData + nNext, (unsigned long long)nTail * sizeof(Delegate_140ECD3B0));
        nSize = nTail + nIndex;
    }
    __forceinline void Remove(void* pObject, void (*pfnCall)())
    {
        SpinGuard_140ECD3B0 tGuard(&nLock);
        unsigned int nIndex = FindLast(pObject, pfnCall);
        if (nIndex != g_0000000141C48F60)
        {
            Erase(nIndex);
            ++nVersion;
        }
    }
};
extern Event_140F24540 g_0000000141DCBD80;   // 0x0000000141DCBD80
// iblis: differs the same record under this unit's own type name

struct Owner_F5B7C0;
void sub_0000000140ECE2E0(Owner_F5B7C0* pOwner);   // 0x0000000140ECE2E0
// iblis: differs the same record under this unit's own type name
void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
struct RefArray_140777760;
void sub_0000000140777760(RefArray_140777760* pArray);   // 0x0000000140777760
// iblis: differs the same record under this unit's own type name
// A list of functions to call when something happens.
struct CallbackList_140E81F20
{
    void* pData;                            // 0x00
    char pad08[0x10];

    void sub_0000000140E81F20(void* pArgument);   // 0x0000000140E81F20
};
struct Array_140ECC000;
void sub_0000000140ECC000(Array_140ECC000* pThis);   // 0x0000000140ECC000
struct Object_140ECF980;
void sub_0000000140ECF980(Object_140ECF980* pThis);   // 0x0000000140ECF980
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern void* g_00000001416C2D50[];   // 0x00000001416C2D50

// An array of counted references.
struct Refs_140ECD3B0
{
    void* pData;                            // 0x00
    int nCount;                             // 0x08
    int nCapacity;                          // 0x0C

    __forceinline ~Refs_140ECD3B0() { sub_0000000140777760(reinterpret_cast<RefArray_140777760*>(this)); }
};
struct Counted_140ECD3B0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
// A counted reference.
struct Ref_140ECD3B0
{
    Counted_140ECD3B0* pObject;             // 0x00

    __forceinline ~Ref_140ECD3B0()
    {
        Counted_140ECD3B0* const p = pObject;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            Free_140ECD3B0(p);
        }
    }
};
// A buffer list: the buffer, and what a list of callbacks keeps after it.
struct List_140ECD3B0
{
    Buffer_140ECD3B0 tBuffer;               // 0x00
    char pad08[0x10];
};
struct Object_140ECD3B0
{
    const void* pVtbl;                      // 0x000
    char pad008[0x10];
    char aSection[0x28];                    // 0x018
    char a40[0x138];                        // 0x040
    char a178[0x10];                        // 0x178
    void* p188;                             // 0x188
    Buffer_140ECD3B0* p190;                 // 0x190
    Ref_140ECD3B0 t198;                     // 0x198
    Refs_140ECD3B0 a1A0[2];                 // 0x1A0
    char pad1C0[0xC];
    bool bListens;                          // 0x1CC
    char pad1CD[0x23];
    List_140ECD3B0 aLists[4];               // 0x1F0

    void sub_0000000140ECD3B0();
};

// Tells who listens that the object goes, stops listening itself and gives everything back.
// 0x0000000140ECD3B0
void Object_140ECD3B0::sub_0000000140ECD3B0()
{
    pVtbl = g_00000001416C2D50;
    reinterpret_cast<CallbackList_140E81F20*>(&aLists[2])->sub_0000000140E81F20(this);
    if (p188)
        p188 = nullptr;
    if (Buffer_140ECD3B0* const p = p190)
    {
        p->~Buffer_140ECD3B0();
        Free_140ECD3B0(p);
    }
    p190 = nullptr;
    if (bListens)
        g_0000000141DCBD80.Remove(sub_00000001402DCFB0(this), reinterpret_cast<void (*)()>(sub_0000000140ECE2E0));
    aLists[3].tBuffer.~Buffer_140ECD3B0();
    aLists[2].tBuffer.~Buffer_140ECD3B0();
    aLists[1].tBuffer.~Buffer_140ECD3B0();
    aLists[0].tBuffer.~Buffer_140ECD3B0();
    a1A0[1].~Refs_140ECD3B0();
    a1A0[0].~Refs_140ECD3B0();
    t198.~Ref_140ECD3B0();
    sub_0000000140ECC000(reinterpret_cast<Array_140ECC000*>(a178));
    sub_0000000140ECF980(reinterpret_cast<Object_140ECF980*>(a40));
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(aSection));
}
