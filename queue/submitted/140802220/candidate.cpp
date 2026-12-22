#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140802220(void* pMemory)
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
struct SharedRef_140802220
{
    Shared_0000000140614050* pShared;

    __forceinline ~SharedRef_140802220()
    {
        _ReadWriteBarrier();
        Shared_0000000140614050* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_140802220(pLast);
        }
    }
};
struct Object_140802220
{
    char unk0x008[8];
    SharedRef_140802220 t010;               // 0x10
    SharedRef_140802220 t018;               // 0x18
    SharedRef_140802220 t020;               // 0x20

    Object_140802220();
    virtual ~Object_140802220() {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140802220::Object_140802220() {}

// 0x0000000140802220 thunk vdtor:Object_140802220
