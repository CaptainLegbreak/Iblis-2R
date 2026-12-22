#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140FD5D70(void* pMemory)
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
struct SharedRef_140FD5D70
{
    Shared_0000000140614050* pShared;

    __forceinline ~SharedRef_140FD5D70()
    {
        Shared_0000000140614050* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_140FD5D70(pLast);
        }
    }
};
// A buffer the free hook gives back.
struct Buffer_140FD5D70
{
    void* pData;

    __forceinline ~Buffer_140FD5D70()
    {
        // non-original: keeps the load below the vtable store, as the image has it
        if (pData)
        {
            Free_140FD5D70(pData);
            pData = nullptr;
        }
    }
};
struct Object_140FEFA80
{
    virtual ~Object_140FEFA80();   // 0x0000000140FEFA80
    char unk0x008[0x28];
};
struct Object_140FD5D70 : Object_140FEFA80
{
    SharedRef_140FD5D70 t030;               // 0x30
    SharedRef_140FD5D70 t038;               // 0x38
    Buffer_140FD5D70 t040;                  // 0x40

    Object_140FD5D70();
    ~Object_140FD5D70() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140FD5D70::Object_140FD5D70() {}

// 0x0000000140FD5D70 thunk vdtor:Object_140FD5D70
