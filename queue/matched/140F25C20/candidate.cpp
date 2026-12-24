#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140F25C20(void* pMemory)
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
struct SharedRef_140F25C20
{
    Shared_00000001405A5060* pShared;

    __forceinline ~SharedRef_140F25C20()
    {
        Shared_00000001405A5060* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_140F25C20(pLast);
        }
    }
};
// A buffer the free hook gives back.
struct Buffer_140F25C20
{
    void* pData;

    __forceinline ~Buffer_140F25C20()
    {
        if (pData)
        {
            Free_140F25C20(pData);
            pData = nullptr;
        }
    }
};
struct Object_140F25C20
{
    char unk0x000[0x10];
    Buffer_140F25C20 t010;                  // 0x10
    char unk0x018[0x10];
    Buffer_140F25C20 t028;                  // 0x28
    char unk0x030[0x10];
    Buffer_140F25C20 t040;                  // 0x40
    char unk0x048[0x10];
    Buffer_140F25C20 t058;                  // 0x58
    char unk0x060[0x10];
    SharedRef_140F25C20 t070;               // 0x70

};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_140F25C20(Object_140F25C20* pObject)
{
    delete pObject;
}

// 0x0000000140F25C20 thunk vdtor:Object_140F25C20
