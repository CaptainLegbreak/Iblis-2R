#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140FD9AB0(void* pMemory)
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
struct SharedRef_140FD9AB0
{
    Shared_0000000140614050* pShared;

    __forceinline ~SharedRef_140FD9AB0()
    {
        Shared_0000000140614050* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_140FD9AB0(pLast);
        }
    }
};
// A buffer the free hook gives back.
struct Buffer_140FD9AB0
{
    void* pData;

    __forceinline ~Buffer_140FD9AB0()
    {
        if (pData)
        {
            Free_140FD9AB0(pData);
            pData = nullptr;
        }
    }
};
struct Object_140FD9AB0
{
    char unk0x000[0x18];
    SharedRef_140FD9AB0 t018;               // 0x18
    Buffer_140FD9AB0 t020;                  // 0x20
    char unk0x028[8];
    Buffer_140FD9AB0 t030;                  // 0x30
    char unk0x038[8];
    Buffer_140FD9AB0 t040;                  // 0x40

};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_140FD9AB0(Object_140FD9AB0* pObject)
{
    delete pObject;
}

// 0x0000000140FD9AB0 thunk vdtor:Object_140FD9AB0
