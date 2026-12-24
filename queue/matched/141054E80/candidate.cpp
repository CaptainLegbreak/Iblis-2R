#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_141054E80(void* pMemory)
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
struct SharedRef_141054E80
{
    Shared_00000001405A5060* pShared;

    __forceinline ~SharedRef_141054E80()
    {
        Shared_00000001405A5060* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_141054E80(pLast);
        }
    }
};
// A buffer the free hook gives back.
struct Buffer_141054E80
{
    void* pData;

    __forceinline ~Buffer_141054E80()
    {
        if (pData)
        {
            Free_141054E80(pData);
            pData = nullptr;
        }
    }
};
void sub_0000000140777760(void* pThis);   // 0x0000000140777760

struct MemberA_141054E80
{
    char data[0x10];

    __forceinline ~MemberA_141054E80() { sub_0000000140777760((void*)this); }
};
struct Object_141054E80
{
    char unk0x008[0x10];
    MemberA_141054E80 t018;                 // 0x18
    SharedRef_141054E80 t028;               // 0x28
    Buffer_141054E80 t030;                  // 0x30
    char unk0x038[0x10];
    Buffer_141054E80 t048;                  // 0x48
    char unk0x050[0x10];
    Buffer_141054E80 t060;                  // 0x60
    char unk0x068[0x10];
    Buffer_141054E80 t078;                  // 0x78

    Object_141054E80();
    virtual ~Object_141054E80() {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_141054E80::Object_141054E80() {}

// 0x0000000141054E80 thunk vdtor:Object_141054E80
