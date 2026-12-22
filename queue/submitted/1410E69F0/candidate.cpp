#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_1410E69F0(void* pMemory)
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
// non-original: the barrier keeps the pointer's load below the vtable store, as the image has it.
struct SharedRef_1410E69F0
{
    Shared_0000000140614050* pShared;

    __forceinline ~SharedRef_1410E69F0()
    {
        _ReadWriteBarrier();
        Shared_0000000140614050* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_1410E69F0(pLast);
        }
    }
};
// A buffer the free hook gives back.
struct Buffer_1410E69F0
{
    void* pData;

    __forceinline ~Buffer_1410E69F0()
    {
        if (pData)
        {
            Free_1410E69F0(pData);
            pData = nullptr;
        }
    }
};
struct SmallArray_00000001407F08C0;
void sub_00000001407F08C0(SmallArray_00000001407F08C0* pArray);   // 0x00000001407F08C0

struct SmallArray_1410E69F0
{
    char data[0x28];

    __forceinline ~SmallArray_1410E69F0() { sub_00000001407F08C0((SmallArray_00000001407F08C0*)this); }
};
// Blocks carved from one allocation, whose address carries four flag bits.
struct Pool_1410E69F0
{
    unsigned long long nBlock;              // 0x00
    SmallArray_1410E69F0 tFree;             // 0x08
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
                Free_1410E69F0(pMemory);
                nBlock = nFlags;
            }
            nCapacity = 0;
        }
        nCount = 0;
    }
    __forceinline ~Pool_1410E69F0() { Clear(); }
};

struct Object_1410E69F0
{
    char unk0x008[8];
    Pool_1410E69F0 tPool;                   // 0x10
    char unk0x048[8];
    Buffer_1410E69F0 t050;                  // 0x50
    char unk0x058[8];
    SharedRef_1410E69F0 t060;               // 0x60

    Object_1410E69F0();
    virtual ~Object_1410E69F0() {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1410E69F0::Object_1410E69F0() {}

// 0x00000001410E69F0 thunk vdtor:Object_1410E69F0
