#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_1410993A0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// A buffer the free hook gives back.
struct Buffer_1410993A0
{
    void* pData;

    __forceinline ~Buffer_1410993A0()
    {
        if (pData)
        {
            Free_1410993A0(pData);
            pData = nullptr;
        }
    }
};

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
extern int g_0000000141D38140;   // 0x0000000141D38140
struct Guard_14093E9A0;
struct SharedLock_14093E9A0;
Guard_14093E9A0* sub_000000014093E9A0(Guard_14093E9A0* pThis,SharedLock_14093E9A0* pLock);   // 0x000000014093E9A0
void sub_00000001407E7E40(void* dest, const void* source, long long length);   // 0x00000001407E7E40
struct List_1407FC010;
void sub_00000001407FD730(List_1407FC010* self);   // 0x00000001407FD730
void sub_000000014109A050();   // 0x000000014109A050

struct SpinGuard_1410993A0
{
    long volatile* pLock;

    __forceinline explicit SpinGuard_1410993A0(long volatile* p) { sub_000000014093E9A0(reinterpret_cast<Guard_14093E9A0*>(this), (SharedLock_14093E9A0*)((void*)p)); }
    __forceinline ~SpinGuard_1410993A0()
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
};
// A bound call: an object and the function to call with it.
struct Delegate_1410993A0
{
    void* pObject;                          // 0x00
    void (*pfnCall)();                      // 0x08
};
struct Event_1410993A0
{
    Delegate_1410993A0* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    int volatile nVersion;                  // 0x14

    __forceinline unsigned int FindLast(void* pObject, void (*pfnCall)()) const
    {
        unsigned int i = nSize;
        while (i)
        {
            const Delegate_1410993A0* p = pData;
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
            sub_00000001407E7E40(pData + nIndex, pData + nNext, (unsigned long long)nTail * sizeof(Delegate_1410993A0));
        nSize = nTail + nIndex;
    }
    __forceinline void Remove(void* pObject, void (*pfnCall)())
    {
        SpinGuard_1410993A0 tGuard(&nLock);
        unsigned int nIndex = FindLast(pObject, pfnCall);
        if (nIndex != g_0000000141D38140)
        {
            Erase(nIndex);
            ++nVersion;
        }
    }
};
extern Event_1410993A0 g_0000000141EBB618;   // 0x0000000141EBB618
// iblis: differs the event itself; the units that declare it char only pass its address

struct Lock_1410993A0
{
    char tSection[40];

    __forceinline ~Lock_1410993A0() { DeleteCriticalSection(tSection); }
};
struct Table_1410993A0
{
    void* unk0x00;
    Buffer_1410993A0 tBuffer;               // 0x08

    __forceinline ~Table_1410993A0() { sub_00000001407FD730((List_1407FC010*)this); }
};

struct Base_1410993A0
{
    virtual ~Base_1410993A0() {}
};
struct Object_1410993A0 : Base_1410993A0
{
    Lock_1410993A0 tLock;                   // 0x08
    Table_1410993A0 tTable;                 // 0x30

    Object_1410993A0();
    ~Object_1410993A0() override { g_0000000141EBB618.Remove(this, sub_000000014109A050); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1410993A0::Object_1410993A0() {}

// 0x00000001410993A0 thunk vdtor:Object_1410993A0
