// Ported by tools/clone_port.py from the verified 0x0000000141003240 (sub_0000000141003240): the same code once relocations are masked.
void* sub_0000000141005670(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, bool bH, void* pI);   // 0x0000000141005670
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
// 0x0000000141003340
void* sub_0000000141003340(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI)
{
    return sub_0000000141005670(pA, pB, pC, pD, pE, pF, nG, false, pI);
}
