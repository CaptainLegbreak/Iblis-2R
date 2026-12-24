#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_141062720(void* pMemory)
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
// non-original: the barrier keeps the pointer's load below the vtable store, as the image has it.
struct SharedRef_141062720
{
    Shared_00000001405A5060* pShared;

    __forceinline ~SharedRef_141062720()
    {
        _ReadWriteBarrier();
        Shared_00000001405A5060* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_141062720(pLast);
        }
    }
};
// A buffer the free hook gives back.
struct Buffer_141062720
{
    void* pData;

    __forceinline ~Buffer_141062720()
    {
        if (pData)
        {
            Free_141062720(pData);
            pData = nullptr;
        }
    }
};
struct SmallArray_000000014077F7A0;
void sub_000000014077F7A0(SmallArray_000000014077F7A0* pArray);   // 0x000000014077F7A0

struct SmallArray_141062720
{
    char data[0x28];

    __forceinline ~SmallArray_141062720() { sub_000000014077F7A0((SmallArray_000000014077F7A0*)this); }
};
// Blocks carved from one allocation, whose address carries four flag bits.
struct Pool_141062720
{
    unsigned long long nBlock;              // 0x00
    SmallArray_141062720 tFree;             // 0x08
    int nCapacity;                          // 0x30
    int nCount;                             // 0x34

    __forceinline void Clear()
    {
        if (nCapacity)
        {
            unsigned long long nFlags = nBlock & 15;
            void* pMemory = (void*)(nBlock - nFlags);
            if (pMemory)
            {
                Free_141062720(pMemory);
                nBlock = nFlags;
            }
            nCapacity = 0;
        }
        nCount = 0;
    }
    __forceinline ~Pool_141062720() { Clear(); }
};

struct Object_141062720
{
    char unk0x008[8];
    Pool_141062720 tPool;                   // 0x10
    char unk0x048[8];
    Buffer_141062720 t050;                  // 0x50
    char unk0x058[8];
    SharedRef_141062720 t060;               // 0x60

    Object_141062720();
    virtual ~Object_141062720() {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_141062720::Object_141062720() {}

// 0x0000000141062720 thunk vdtor:Object_141062720
