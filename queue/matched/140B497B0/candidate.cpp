#include "D2R/Allocator.h"
extern void* g_000000014177A080[];   // 0x000000014177A080
extern void* g_000000014177A070[];   // 0x000000014177A070
struct Stream_140B54670;
void sub_0000000140B54670(Stream_140B54670* pStream);   // 0x0000000140B54670
extern void* g_0000000141777478[];   // 0x0000000141777478

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140B497B0
void* sub_0000000140B497B0(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014177A080;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x40) = g_000000014177A070;
    sub_0000000140B54670((Stream_140B54670*)(reinterpret_cast<char*>(pObject) + 0xE8));
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = (const char*)g_0000000141777478;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
