#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140FA9F50(void* pMemory)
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
struct SharedRef_140FA9F50
{
    Shared_0000000140614050* pShared;

    __forceinline ~SharedRef_140FA9F50()
    {
        Shared_0000000140614050* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_140FA9F50(pLast);
        }
    }
};
// A buffer the free hook gives back.
struct Buffer_140FA9F50
{
    void* pData;

    __forceinline ~Buffer_140FA9F50()
    {
        if (pData)
        {
            Free_140FA9F50(pData);
            pData = nullptr;
        }
    }
};
struct Object_140FA9F50
{
    char unk0x000[0x10];
    Buffer_140FA9F50 t010;                  // 0x10
    char unk0x018[0x10];
    Buffer_140FA9F50 t028;                  // 0x28
    char unk0x030[0x10];
    Buffer_140FA9F50 t040;                  // 0x40
    char unk0x048[0x10];
    Buffer_140FA9F50 t058;                  // 0x58
    char unk0x060[0x10];
    SharedRef_140FA9F50 t070;               // 0x70

};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_140FA9F50(Object_140FA9F50* pObject)
{
    delete pObject;
}

// 0x0000000140FA9F50 thunk vdtor:Object_140FA9F50
