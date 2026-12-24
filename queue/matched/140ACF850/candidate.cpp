#include "D2R/Allocator.h"
extern void* g_000000014168CDB8[];   // 0x000000014168CDB8
extern void* g_000000014168CDE8[];   // 0x000000014168CDE8
struct Stream_140ADA710;
void sub_0000000140ADA710(Stream_140ADA710* pStream);   // 0x0000000140ADA710
extern void* g_000000014168A150[];   // 0x000000014168A150

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140ACF850
void* sub_0000000140ACF850(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014168CDB8;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x40) = g_000000014168CDE8;
    sub_0000000140ADA710((Stream_140ADA710*)(reinterpret_cast<char*>(pObject) + 0xE8));
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = (const char*)g_000000014168A150;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
