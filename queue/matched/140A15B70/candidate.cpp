#include "D2R/Allocator.h"
struct D2Object140A16E50Strc;
void sub_0000000140A16E50(D2Object140A16E50Strc* pObject);   // 0x0000000140A16E50
void sub_0000000140A17520(char* pThis);   // 0x0000000140A17520
extern const char g_0000000141762FC8[];   // 0x0000000141762FC8
extern const char g_0000000141762FF8[];   // 0x0000000141762FF8
extern const char g_000000014173CBA8[];   // 0x000000014173CBA8

struct Object_140A15B70
{
    const void* pVtbl;          // 0x00
    const void* pMemberVtbl;    // 0x08
};

// Scalar deleting destructor (compiler-made in the original): sets this class's vtables, destroys the member at +0x08,
// resets to the base vtable, then frees the object when asked to.
// 0x0000000140A15B70
Object_140A15B70* sub_0000000140A15B70(Object_140A15B70* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141762FC8;
    pObject->pMemberVtbl = g_0000000141762FF8;
    sub_0000000140A17520(reinterpret_cast<char*>(&pObject->pMemberVtbl));
    sub_0000000140A16E50(reinterpret_cast<D2Object140A16E50Strc*>(&pObject->pMemberVtbl));
    pObject->pVtbl = g_000000014173CBA8;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
