#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_1410D9150(void* pMemory)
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
struct SharedRef_1410D9150
{
    Shared_0000000140614050* pShared;

    __forceinline ~SharedRef_1410D9150()
    {
        Shared_0000000140614050* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_1410D9150(pLast);
        }
    }
};
// A buffer the free hook gives back.
struct Buffer_1410D9150
{
    void* pData;

    __forceinline ~Buffer_1410D9150()
    {
        if (pData)
        {
            Free_1410D9150(pData);
            pData = nullptr;
        }
    }
};
void sub_00000001407E8880(void* pThis);   // 0x00000001407E8880

struct MemberA_1410D9150
{
    char data[0x10];

    __forceinline ~MemberA_1410D9150() { sub_00000001407E8880((void*)this); }
};
struct Object_1410D9150
{
    char unk0x008[0x10];
    MemberA_1410D9150 t018;                 // 0x18
    SharedRef_1410D9150 t028;               // 0x28
    Buffer_1410D9150 t030;                  // 0x30
    char unk0x038[0x10];
    Buffer_1410D9150 t048;                  // 0x48
    char unk0x050[0x10];
    Buffer_1410D9150 t060;                  // 0x60
    char unk0x068[0x10];
    Buffer_1410D9150 t078;                  // 0x78

    Object_1410D9150();
    virtual ~Object_1410D9150() {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1410D9150::Object_1410D9150() {}

// 0x00000001410D9150 thunk vdtor:Object_1410D9150
