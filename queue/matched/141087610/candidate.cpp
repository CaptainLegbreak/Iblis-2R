// Ported by tools/clone_port.py from the verified 0x0000000141087510 (sub_0000000141087510): the same code once relocations are masked.
void* sub_0000000141089940(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, bool bH, void* pI);   // 0x0000000141089940
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
// 0x0000000141087610
void* sub_0000000141087610(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI)
{
    return sub_0000000141089940(pA, pB, pC, pD, pE, pF, nG, false, pI);
}
