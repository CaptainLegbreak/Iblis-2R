#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140F557E0(void* pMemory)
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
struct SharedRef_140F557E0
{
    Shared_00000001405A5060* pShared;

    __forceinline ~SharedRef_140F557E0()
    {
        Shared_00000001405A5060* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_140F557E0(pLast);
        }
    }
};
// A buffer the free hook gives back.
struct Buffer_140F557E0
{
    void* pData;

    __forceinline ~Buffer_140F557E0()
    {
        if (pData)
        {
            Free_140F557E0(pData);
            pData = nullptr;
        }
    }
};
struct Object_140F557E0
{
    char unk0x000[0x18];
    SharedRef_140F557E0 t018;               // 0x18
    Buffer_140F557E0 t020;                  // 0x20
    char unk0x028[8];
    Buffer_140F557E0 t030;                  // 0x30
    char unk0x038[8];
    Buffer_140F557E0 t040;                  // 0x40

};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_140F557E0(Object_140F557E0* pObject)
{
    delete pObject;
}

// 0x0000000140F557E0 thunk vdtor:Object_140F557E0
