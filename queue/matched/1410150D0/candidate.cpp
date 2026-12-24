#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_1410150D0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// A buffer the free hook gives back.
struct Buffer_1410150D0
{
    void* pData;

    __forceinline ~Buffer_1410150D0()
    {
        if (pData)
        {
            Free_1410150D0(pData);
            pData = nullptr;
        }
    }
};

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Guard_1408CD130;
struct SharedLock_1408CD130;
Guard_1408CD130* sub_00000001408CD130(Guard_1408CD130* pThis,SharedLock_1408CD130* pLock);   // 0x00000001408CD130
void sub_0000000140776D20(void* dest, const void* source, long long length);   // 0x0000000140776D20
struct Table_140EB9A20;
void sub_000000014078C610(Table_140EB9A20* self);   // 0x000000014078C610
void sub_0000000141015D80();   // 0x0000000141015D80

struct SpinGuard_1410150D0
{
    long volatile* pLock;

    __forceinline explicit SpinGuard_1410150D0(long volatile* p) { sub_00000001408CD130(reinterpret_cast<Guard_1408CD130*>(this), (SharedLock_1408CD130*)((void*)p)); }
    __forceinline ~SpinGuard_1410150D0()
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
};
// A bound call: an object and the function to call with it.
struct Delegate_1410150D0
{
    void* pObject;                          // 0x00
    void (*pfnCall)();                      // 0x08
};
struct Event_140F24540
{
    Delegate_1410150D0* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    int volatile nVersion;                  // 0x14

    __forceinline unsigned int FindLast(void* pObject, void (*pfnCall)()) const
    {
        unsigned int i = nSize;
        while (i)
        {
            const Delegate_1410150D0* p = pData;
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
            sub_0000000140776D20(pData + nIndex, pData + nNext, (unsigned long long)nTail * sizeof(Delegate_1410150D0));
        nSize = nTail + nIndex;
    }
    __forceinline void Remove(void* pObject, void (*pfnCall)())
    {
        SpinGuard_1410150D0 tGuard(&nLock);
        unsigned int nIndex = FindLast(pObject, pfnCall);
        if (nIndex != g_0000000141C48F60)
        {
            Erase(nIndex);
            ++nVersion;
        }
    }
};
extern Event_140F24540 g_0000000141DCC178;   // 0x0000000141DCC178

struct Lock_1410150D0
{
    char tSection[40];

    __forceinline ~Lock_1410150D0() { DeleteCriticalSection(tSection); }
};
struct Table_1410150D0
{
    void* unk0x00;
    Buffer_1410150D0 tBuffer;               // 0x08

    __forceinline ~Table_1410150D0() { sub_000000014078C610((Table_140EB9A20*)this); }
};

struct Base_1410150D0
{
    virtual ~Base_1410150D0() {}
};
struct Object_1410150D0 : Base_1410150D0
{
    Lock_1410150D0 tLock;                   // 0x08
    Table_1410150D0 tTable;                 // 0x30

    Object_1410150D0();
    ~Object_1410150D0() override { g_0000000141DCC178.Remove(this, sub_0000000141015D80); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1410150D0::Object_1410150D0() {}

// 0x00000001410150D0 thunk vdtor:Object_1410150D0
