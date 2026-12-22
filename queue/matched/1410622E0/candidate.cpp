#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_1410622E0(void* pMemory)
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
struct SharedRef_1410622E0
{
    Shared_0000000140614050* pShared;

    __forceinline ~SharedRef_1410622E0()
    {
        Shared_0000000140614050* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_1410622E0(pLast);
        }
    }
};
// A buffer the free hook gives back.
struct Buffer_1410622E0
{
    void* pData;

    __forceinline ~Buffer_1410622E0()
    {
        if (pData)
        {
            Free_1410622E0(pData);
            pData = nullptr;
        }
    }
};

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
struct Buffer_1410CFA90;
void sub_00000001410CFA90(Buffer_1410CFA90* pBuffer);   // 0x00000001410CFA90

struct Lock_1410622E0
{
    char tSection[40];

    __forceinline ~Lock_1410622E0() { DeleteCriticalSection(tSection); }
};
struct MemberA_1410622E0
{
    char data[0x58];

    __forceinline ~MemberA_1410622E0() { sub_00000001410CFA90((Buffer_1410CFA90*)this); }
};
struct Object_1410622E0
{
    char unk0x008[8];
    MemberA_1410622E0 t010;                 // 0x010
    SharedRef_1410622E0 t068;               // 0x068
    char unk0x070[8];
    Lock_1410622E0 t078;                    // 0x078
    char unk0x0a0[8];
    Lock_1410622E0 t0A8;                    // 0x0A8
    char unk0x0d0[0x50];
    Lock_1410622E0 t120;                    // 0x120
    char unk0x148[0x10];
    Lock_1410622E0 t158;                    // 0x158
    char unk0x180[0x20];
    Lock_1410622E0 t1A0;                    // 0x1A0
    Buffer_1410622E0 t1C8;                  // 0x1C8

    Object_1410622E0();
    virtual ~Object_1410622E0() { sub_0000000141062400(); }
    void sub_0000000141062400();            // 0x0000000141062400
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1410622E0::Object_1410622E0() {}

// 0x00000001410622E0 thunk vdtor:Object_1410622E0
