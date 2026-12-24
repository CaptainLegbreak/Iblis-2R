#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140F56470(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
// non-original: the barrier keeps the pointer's load below the vtable store, as the image has it.
struct SharedRef_140F56470
{
    Shared_00000001405A5060* pShared;

    __forceinline ~SharedRef_140F56470()
    {
        _ReadWriteBarrier();
        Shared_00000001405A5060* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_140F56470(pLast);
        }
    }
};
// An object with a reference count; the last release destroys it.
struct Counted_140F56470
{
    virtual void Vf0();
    virtual void Destroy();
    long volatile nRefs;                    // 0x08
};
struct CountedRef_140F56470
{
    Counted_140F56470* pCounted;

    __forceinline ~CountedRef_140F56470()
    {
        Counted_140F56470* pLast = pCounted;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
            pLast->Destroy();
    }
};

struct Object_140F56470
{
    char unk0x008[0x18];
    CountedRef_140F56470 t020;              // 0x20
    char unk0x028[8];
    SharedRef_140F56470 t030;               // 0x30
    SharedRef_140F56470 t038;               // 0x38
    SharedRef_140F56470 t040;               // 0x40

    Object_140F56470();
    virtual ~Object_140F56470() {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140F56470::Object_140F56470() {}

// 0x0000000140F56470 thunk vdtor:Object_140F56470
