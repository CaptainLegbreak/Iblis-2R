// Ported by tools/clone_port.py from the verified 0x00000001412A04B0 (sub_00000001412A04B0): the same code once relocations are masked.
extern const void* g_000000014162BCF0[];   // 0x000000014162BCF0
extern const void* g_00000001416673A8[];   // 0x00000001416673A8

struct Object_00000001412A04B0 { void** pVtable; void* pFirst; void* pSecond; void* pThird; };

// 0x00000001407558A0
Object_00000001412A04B0* sub_00000001407558A0(Object_00000001412A04B0* pThis, Object_00000001412A04B0* pMoved)
{
    pMoved->pVtable = (void**)g_000000014162BCF0;
    pMoved->pFirst = pThis->pFirst;
    pMoved->pSecond = pThis->pSecond;
    pThis->pFirst = nullptr;
    pThis->pSecond = nullptr;
    pMoved->pThird = pThis->pThird;
    pMoved->pVtable = (void**)g_00000001416673A8;
    return pMoved;
}
