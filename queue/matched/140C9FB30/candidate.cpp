#include "D2R/Allocator.h"
// 0x0000000140C9FB30  lane 2r-djd1
// Runs the shared teardown, then frees the block held at +0x10: first its data through the
// default allocator, then the block itself through the allocator at 0x141D0B100.

struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100

struct Block_140C9FB30
{
    void* pData;                                // 0x00
};

struct Object_140C9FB30
{
    char pad00[0x10];
    Block_140C9FB30* pBlock;                    // 0x10

    void Release();
};

// 0x0000000140C9FB30
void Object_140C9FB30::Release()
{
    Block_140C9FB30* pOld = pBlock;
    sub_00000001407D0100();
    if (!pOld)
        return;
    void* pData = pOld->pData;
    if (pData)
        GetAllocator()->Free(pData);
    reinterpret_cast<IAllocator*>((char*)&allocator)->Free(pOld);
}
