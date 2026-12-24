#include "D2R/Allocator.h"
void sub_00000001405F4490(void* pObject);   // 0x00000001405F4490
// iblis: differs called here as the owned object's destructor, with only the object; other units pass more arguments

struct Holder_1406656F0
{
    char pad00[0x10];
    void* pObject;                          // 0x10
};

// Destroys and frees the owned object (when there is one); returns the holder.
// 0x00000001406656F0
Holder_1406656F0* sub_00000001406656F0(Holder_1406656F0* pHolder)
{
    void* pObject = pHolder->pObject;
    if (pObject)
    {
        sub_00000001405F4490(pObject);
        GetAllocator()->Free(pObject);
    }
    return pHolder;
}
