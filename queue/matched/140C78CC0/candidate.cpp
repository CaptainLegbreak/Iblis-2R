#include "D2R/Allocator.h"
struct Owner_140C06D10
{
    ~Owner_140C06D10();   // 0x0000000140C06D10
};
extern const char g_000000014178BF00[];   // 0x000000014178BF00
extern const char g_000000014178BE90[];   // 0x000000014178BE90

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140C78CC0
void* sub_0000000140C78CC0(void* pObject, unsigned int nFlags)
{
    ((Owner_140C06D10*)(reinterpret_cast<char*>(pObject) + 0x18))->~Owner_140C06D10();
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x8) = g_000000014178BF00;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014178BE90;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
