#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140FDE010(void* pMemory)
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
struct SharedRef_140FDE010
{
    Shared_00000001405A5060* pShared;

    __forceinline ~SharedRef_140FDE010()
    {
        Shared_00000001405A5060* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_140FDE010(pLast);
        }
    }
};
// A buffer the free hook gives back.
struct Buffer_140FDE010
{
    void* pData;

    __forceinline ~Buffer_140FDE010()
    {
        if (pData)
        {
            Free_140FDE010(pData);
            pData = nullptr;
        }
    }
};

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
struct Buffer_14104B7C0;
void sub_000000014104B7C0(Buffer_14104B7C0* pBuffer);   // 0x000000014104B7C0

struct Lock_140FDE010
{
    char tSection[40];

    __forceinline ~Lock_140FDE010() { DeleteCriticalSection(tSection); }
};
struct MemberA_140FDE010
{
    char data[0x58];

    __forceinline ~MemberA_140FDE010() { sub_000000014104B7C0((Buffer_14104B7C0*)this); }
};
struct Object_140FDE010
{
    char unk0x008[8];
    MemberA_140FDE010 t010;                 // 0x010
    SharedRef_140FDE010 t068;               // 0x068
    char unk0x070[8];
    Lock_140FDE010 t078;                    // 0x078
    char unk0x0a0[8];
    Lock_140FDE010 t0A8;                    // 0x0A8
    char unk0x0d0[0x50];
    Lock_140FDE010 t120;                    // 0x120
    char unk0x148[0x10];
    Lock_140FDE010 t158;                    // 0x158
    char unk0x180[0x20];
    Lock_140FDE010 t1A0;                    // 0x1A0
    Buffer_140FDE010 t1C8;                  // 0x1C8

    Object_140FDE010();
    virtual ~Object_140FDE010() { sub_0000000140FDE130(); }
    void sub_0000000140FDE130();            // 0x0000000140FDE130
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140FDE010::Object_140FDE010() {}

// 0x0000000140FDE010 thunk vdtor:Object_140FDE010
