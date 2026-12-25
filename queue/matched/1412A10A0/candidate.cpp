// Ported by tools/clone_port.py from the verified 0x00000001412A04B0 (sub_00000001412A04B0): the same code once relocations are masked.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014170A778[];   // 0x000000014170A778

struct Object_00000001412A04B0 { void** pVtable; void* pFirst; void* pSecond; void* pThird; };

// 0x00000001412A10A0
Object_00000001412A04B0* sub_00000001412A10A0(Object_00000001412A04B0* pThis, Object_00000001412A04B0* pMoved)
{
    pMoved->pVtable = g_000000014162B7F8;
    pMoved->pFirst = pThis->pFirst;
    pMoved->pSecond = pThis->pSecond;
    pThis->pFirst = nullptr;
    pThis->pSecond = nullptr;
    pMoved->pThird = pThis->pThird;
    pMoved->pVtable = g_000000014170A778;
    return pMoved;
}
