// Classifies bits 6.. of 0x141A64EE0(nValue): 0 stays 0, below 11 gives 1, below 21 gives 2, else 3. Written from
// the disassembly.

unsigned int sub_0000000141A64EE0(unsigned int nValue);   // 0x0000000141A64EE0

// 0x00000001411137C0
int sub_00000001411137C0(void* pUnused, unsigned int nValue)
{
    const unsigned int nLevel = sub_0000000141A64EE0(nValue) >> 6;
    if (!nLevel)
        return 0;
    if (nLevel < 11)
        return 1;
    return nLevel < 21 ? 2 : 3;
}
