#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140F51AA0(void* pMemory)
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
struct SharedRef_140F51AA0
{
    Shared_00000001405A5060* pShared;

    __forceinline ~SharedRef_140F51AA0()
    {
        Shared_00000001405A5060* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_140F51AA0(pLast);
        }
    }
};
// A buffer the free hook gives back.
struct Buffer_140F51AA0
{
    void* pData;

    __forceinline ~Buffer_140F51AA0()
    {
        // non-original: keeps the load below the vtable store, as the image has it
        if (pData)
        {
            Free_140F51AA0(pData);
            pData = nullptr;
        }
    }
};
struct Object_140F6B7B0
{
    virtual ~Object_140F6B7B0();   // 0x0000000140F6B7B0
    char unk0x008[0x28];
};
struct Object_140F51AA0 : Object_140F6B7B0
{
    SharedRef_140F51AA0 t030;               // 0x30
    SharedRef_140F51AA0 t038;               // 0x38
    Buffer_140F51AA0 t040;                  // 0x40

    Object_140F51AA0();
    ~Object_140F51AA0() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140F51AA0::Object_140F51AA0() {}

// 0x0000000140F51AA0 thunk vdtor:Object_140F51AA0
