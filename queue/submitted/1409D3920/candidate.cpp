#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_1409D3920(void* pMemory)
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
struct SharedRef_1409D3920
{
    Shared_0000000140614050* pShared;

    __forceinline ~SharedRef_1409D3920()
    {
        Shared_0000000140614050* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_1409D3920(pLast);
        }
    }
};
void* sub_00000001409D3A40(void* pThis);   // 0x00000001409D3A40
void sub_00000001409D50B0(void* pOwner, unsigned long long nKey);   // 0x00000001409D50B0

struct Object_1409B3810
{
    virtual ~Object_1409B3810();   // 0x00000001409B3810
    char unk0x008[0x118];
};
struct Object_1409D3920 : Object_1409B3810
{
    SharedRef_1409D3920 t120;               // 0x120
    char unk0x128[8];
    SharedRef_1409D3920 t130;               // 0x130
    char unk0x138[8];
    unsigned long long nRegistration;       // 0x140

    Object_1409D3920();
    ~Object_1409D3920() override { Unregister(); }
    __forceinline void Unregister()
    {
        if (nRegistration)
        {
            sub_00000001409D50B0(this, (unsigned long long)sub_00000001409D3A40(this));
            nRegistration = 0;
        }
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1409D3920::Object_1409D3920() {}

// 0x00000001409D3920 thunk vdtor:Object_1409D3920
