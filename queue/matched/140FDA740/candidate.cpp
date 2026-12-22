#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140FDA740(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
// non-original: the barrier keeps the pointer's load below the vtable store, as the image has it.
struct SharedRef_140FDA740
{
    Shared_0000000140614050* pShared;

    __forceinline ~SharedRef_140FDA740()
    {
        _ReadWriteBarrier();
        Shared_0000000140614050* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_140FDA740(pLast);
        }
    }
};
// An object with a reference count; the last release destroys it.
struct Counted_140FDA740
{
    virtual void Vf0();
    virtual void Destroy();
    long volatile nRefs;                    // 0x08
};
struct CountedRef_140FDA740
{
    Counted_140FDA740* pCounted;

    __forceinline ~CountedRef_140FDA740()
    {
        Counted_140FDA740* pLast = pCounted;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
            pLast->Destroy();
    }
};

struct Object_140FDA740
{
    char unk0x008[0x18];
    CountedRef_140FDA740 t020;              // 0x20
    char unk0x028[8];
    SharedRef_140FDA740 t030;               // 0x30
    SharedRef_140FDA740 t038;               // 0x38
    SharedRef_140FDA740 t040;               // 0x40

    Object_140FDA740();
    virtual ~Object_140FDA740() {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140FDA740::Object_140FDA740() {}

// 0x0000000140FDA740 thunk vdtor:Object_140FDA740
