#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140FA8870(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// A buffer the free hook gives back.
struct Buffer_140FA8870
{
    void* pData;

    __forceinline ~Buffer_140FA8870()
    {
        if (pData)
        {
            Free_140FA8870(pData);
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
void sub_0000000140FA9DC0();   // 0x0000000140FA9DC0

struct SpinGuard_140FA8870
{
    long volatile* pLock;

    __forceinline explicit SpinGuard_140FA8870(long volatile* p) { sub_000000014093E9A0(reinterpret_cast<Guard_14093E9A0*>(this), (SharedLock_14093E9A0*)((void*)p)); }
    __forceinline ~SpinGuard_140FA8870()
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
};
// A bound call: an object and the function to call with it.
struct Delegate_140FA8870
{
    void* pObject;                          // 0x00
    void (*pfnCall)();                      // 0x08
};
struct Event_140FA8870
{
    Delegate_140FA8870* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    int volatile nVersion;                  // 0x14

    __forceinline unsigned int FindLast(void* pObject, void (*pfnCall)()) const
    {
        unsigned int i = nSize;
        while (i)
        {
            const Delegate_140FA8870* p = pData;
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
            sub_00000001407E7E40(pData + nIndex, pData + nNext, (unsigned long long)nTail * sizeof(Delegate_140FA8870));
        nSize = nTail + nIndex;
    }
    __forceinline void Remove(void* pObject, void (*pfnCall)())
    {
        SpinGuard_140FA8870 tGuard(&nLock);
        unsigned int nIndex = FindLast(pObject, pfnCall);
        if (nIndex != g_0000000141D38140)
        {
            Erase(nIndex);
            ++nVersion;
        }
    }
};
extern Event_140FA8870 g_0000000141EBB618;   // 0x0000000141EBB618
// iblis: differs the event itself; the units that declare it char only pass its address

struct Lock_140FA8870
{
    char tSection[40];

    __forceinline ~Lock_140FA8870() { DeleteCriticalSection(tSection); }
};
struct Table_140FA8870
{
    void* unk0x00;
    Buffer_140FA8870 tBuffer;               // 0x08

    __forceinline ~Table_140FA8870() { sub_00000001407FD730((List_1407FC010*)this); }
};

struct Base_140FA8870
{
    virtual ~Base_140FA8870() {}
};
struct Object_140FA8870 : Base_140FA8870
{
    Lock_140FA8870 tLock;                   // 0x08
    Table_140FA8870 tTable;                 // 0x30

    Object_140FA8870();
    ~Object_140FA8870() override { g_0000000141EBB618.Remove(this, sub_0000000140FA9DC0); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140FA8870::Object_140FA8870() {}

// 0x0000000140FA8870 thunk vdtor:Object_140FA8870
