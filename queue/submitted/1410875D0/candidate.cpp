// Ported by tools/clone_port.py from the verified 0x0000000141087510 (sub_0000000141087510): the same code once relocations are masked.
void* sub_00000001410893A0(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, bool bH, void* pI);   // 0x00000001410893A0
// 0x00000001410875D0
void* sub_00000001410875D0(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI)
{
    return sub_00000001410893A0(pA, pB, pC, pD, pE, pF, nG, false, pI);
}
