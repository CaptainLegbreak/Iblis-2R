// Ported by tools/clone_port.py from the verified 0x0000000141087510 (sub_0000000141087510): the same code once relocations are masked.
void* sub_0000000141088DA0(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, bool bH, void* pI);   // 0x0000000141088DA0
// 0x0000000141087590
void* sub_0000000141087590(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI)
{
    return sub_0000000141088DA0(pA, pB, pC, pD, pE, pF, nG, false, pI);
}
