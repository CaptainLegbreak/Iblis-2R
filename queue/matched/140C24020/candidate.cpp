#include "D2R/Allocator.h"
// 0x0000000140C24020  lane 2r-djd1
// Runs the shared teardown, then frees the block held at +0x10: first its data through the
// default allocator, then the block itself through the allocator at 0x141C1BEE0.

struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0

struct Block_140C24020
{
    void* pData;                                // 0x00
};

struct Object_140C24020
{
    char pad00[0x10];
    Block_140C24020* pBlock;                    // 0x10

    void Release();
};

// 0x0000000140C24020
void Object_140C24020::Release()
{
    Block_140C24020* pOld = pBlock;
    sub_000000014075F1C0();
    if (!pOld)
        return;
    void* pData = pOld->pData;
    if (pData)
        GetAllocator()->Free(pData);
    reinterpret_cast<IAllocator*>((char*)&allocator)->Free(pOld);
}
