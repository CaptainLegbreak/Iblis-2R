#include "D2R/Allocator.h"
void sub_0000000140663DD0(void* pObject);   // 0x0000000140663DD0
// iblis: differs called here as the owned object's destructor, with only the object; other units pass more arguments

struct Holder_1406D5320
{
    char pad00[0x10];
    void* pObject;                          // 0x10
};

// Destroys and frees the owned object (when there is one); returns the holder.
// 0x00000001406D5320
Holder_1406D5320* sub_00000001406D5320(Holder_1406D5320* pHolder)
{
    void* pObject = pHolder->pObject;
    if (pObject)
    {
        sub_0000000140663DD0(pObject);
        GetAllocator()->Free(pObject);
    }
    return pHolder;
}
