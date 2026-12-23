#include "D2R/Allocator.h"
struct sub_0000000140A29E80_Node;
void sub_0000000140A389F0(sub_0000000140A29E80_Node* pNode);   // 0x0000000140A389F0
void sub_0000000140A333B0(sub_0000000140A29E80_Node* pNode);   // 0x0000000140A333B0
extern const char g_0000000141766740[];   // 0x0000000141766740
extern const char g_0000000141765F88[];   // 0x0000000141765F88

struct Object_140A2C1C0
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x18];
    const void* pSecondVtbl;                // 0x20
};

// Scalar deleting destructor (compiler-made in the original): resets both vtables, runs the two destructor steps,
// then frees the object when asked to.
// 0x0000000140A2C1C0
Object_140A2C1C0* sub_0000000140A2C1C0(Object_140A2C1C0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141766740;
    pObject->pSecondVtbl = g_0000000141765F88;
    sub_0000000140A389F0(reinterpret_cast<sub_0000000140A29E80_Node*>(pObject));
    sub_0000000140A333B0(reinterpret_cast<sub_0000000140A29E80_Node*>(pObject));
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
