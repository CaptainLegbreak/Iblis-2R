#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_1410E2690(void* pMemory)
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
struct SharedRef_1410E2690
{
    Shared_0000000140614050* pShared;

    __forceinline ~SharedRef_1410E2690()
    {
        Shared_0000000140614050* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_1410E2690(pLast);
        }
    }
};
void sub_00000001407E8880(void* pThis);   // 0x00000001407E8880

struct Owned_1410E2690
{
    Shared_0000000140614050* p;

    __forceinline ~Owned_1410E2690()
    {
        Shared_0000000140614050* pLast = p;
        if (pLast)
        {
            pLast->Destroy(0);
            Free_1410E2690(pLast);
        }
    }
};
struct MemberA_1410E2690
{
    char data[0x10];

    __forceinline ~MemberA_1410E2690() { sub_00000001407E8880((void*)this); }
};
struct Object_1410E2690
{
    char unk0x008[8];
    MemberA_1410E2690 t010;                 // 0x10
    SharedRef_1410E2690 t020;               // 0x20
    SharedRef_1410E2690 t028;               // 0x28
    Owned_1410E2690 t030;                   // 0x30

    Object_1410E2690();
    virtual ~Object_1410E2690() {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1410E2690::Object_1410E2690() {}

// 0x00000001410E2690 thunk vdtor:Object_1410E2690
