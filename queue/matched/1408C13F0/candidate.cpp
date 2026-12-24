#include "D2R/Allocator.h"
struct Array_1408C18B0;
void sub_00000001408C18B0(Array_1408C18B0* pArray);   // 0x00000001408C18B0

struct Deletable_1408C13F0
{
    virtual void DeletingDtor(unsigned int nFlags);
};

struct Holder_1408C13F0
{
    Deletable_1408C13F0* pObject;           // 0x00
    Array_1408C18B0* pArray;                // 0x08
};

// Deleter: destroys and frees the holder's array, deletes its object, then frees the holder.
// 0x1408C13F0
void sub_00000001408C13F0(void* pContext, Holder_1408C13F0* pHolder)
{
    if (!pHolder)
        return;
    if (Array_1408C18B0* pArray = pHolder->pArray)
    {
        sub_00000001408C18B0(pArray);
        GetAllocator()->Free(pArray);
    }
    if (pHolder->pObject)
        pHolder->pObject->DeletingDtor(1);
    GetAllocator()->Free(pHolder);
}
