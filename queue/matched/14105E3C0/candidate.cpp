#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_14105E3C0(void* pMemory)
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
struct SharedRef_14105E3C0
{
    Shared_00000001405A5060* pShared;

    __forceinline ~SharedRef_14105E3C0()
    {
        Shared_00000001405A5060* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_14105E3C0(pLast);
        }
    }
};
void sub_0000000140777760(void* pThis);   // 0x0000000140777760

struct Owned_14105E3C0
{
    Shared_00000001405A5060* p;

    __forceinline ~Owned_14105E3C0()
    {
        Shared_00000001405A5060* pLast = p;
        if (pLast)
        {
            pLast->Destroy(0);
            Free_14105E3C0(pLast);
        }
    }
};
struct MemberA_14105E3C0
{
    char data[0x10];

    __forceinline ~MemberA_14105E3C0() { sub_0000000140777760((void*)this); }
};
struct Object_14105E3C0
{
    char unk0x008[8];
    MemberA_14105E3C0 t010;                 // 0x10
    SharedRef_14105E3C0 t020;               // 0x20
    SharedRef_14105E3C0 t028;               // 0x28
    Owned_14105E3C0 t030;                   // 0x30

    Object_14105E3C0();
    virtual ~Object_14105E3C0() {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14105E3C0::Object_14105E3C0() {}

// 0x000000014105E3C0 thunk vdtor:Object_14105E3C0
