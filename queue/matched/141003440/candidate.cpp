// Ported by tools/clone_port.py from the verified 0x0000000141003240 (sub_0000000141003240): the same code once relocations are masked.
void* sub_0000000141006D10(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, bool bH, void* pI);   // 0x0000000141006D10
// 0x0000000141003440
void* sub_0000000141003440(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI)
{
    return sub_0000000141006D10(pA, pB, pC, pD, pE, pF, nG, false, pI);
}
