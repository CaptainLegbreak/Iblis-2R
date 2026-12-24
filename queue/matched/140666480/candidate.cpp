#include "D2R/Allocator.h"
void sub_00000001405F4490(void* pObject);   // 0x00000001405F4490
// iblis: differs called as the destructor of the pointed-to object with only that object; the other three parameters of the tree form are not set up by this caller

// Destroys and frees every object in the pointer range [ppFirst, ppLast).
// 0x0000000140666480
void sub_0000000140666480(void** ppFirst, void** ppLast)
{
    for (; ppFirst != ppLast; ++ppFirst)
    {
        void* pObject = *ppFirst;
        if (pObject)
        {
            sub_00000001405F4490(pObject);
            GetAllocator()->Free(pObject);
        }
    }
}
