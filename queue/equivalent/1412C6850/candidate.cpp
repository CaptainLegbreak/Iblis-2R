#include <intrin.h>
#pragma intrinsic(__cpuidex, _xgetbv)

struct CpuidFeature_1412C6850
{
    unsigned char nResultBit;               // 0x00
    signed char nXcrBit;                    // 0x01  negative when no XCR0 state is needed
    unsigned char nBit;                     // 0x02
    unsigned char nRegister;                // 0x03  0 eax, 1 ebx, 2 ecx, 3 edx
    unsigned int nLeaf;                     // 0x04
    unsigned int nSubleaf;                  // 0x08
};

extern const CpuidFeature_1412C6850 g_00000001416D3150[9];   // 0x00000001416D3150

// Returns a mask of the CPU features in the table that cpuid reports, skipping the ones whose XCR0 state the OS
// has not enabled. Bit 0x40 of the argument asks for the XSAVE check; bit 2 assumes SSE state without it.
// 0x00000001412C6850
unsigned int sub_00000001412C6850(unsigned int nFeatures)
{
    struct { int nEax, nEbx, nEcx, nEdx; } tRegs;
    int* aRegs = &tRegs.nEax;
    unsigned int nResult = 0;
    __cpuidex(aRegs, 0, 0);
    unsigned int nLastLeaf = 0xFFFFFFFF;
    unsigned int nLastSubleaf = 0xFFFFFFFF;
    unsigned int nMaxLeaf = aRegs[0];
    unsigned int nMaxSubleaf = 0;
    if (nMaxLeaf >= 7)
    {
        __cpuidex(aRegs, 7, 0);
        nMaxSubleaf = aRegs[0];
    }
    unsigned long long nXcr = 1;
    if (nFeatures & 0x40)
    {
        __cpuidex(aRegs, 1, 0);
        if ((aRegs[2] & 0xC000000) != 0xC000000)
            nFeatures &= ~0x40u;
    }
    if (nFeatures & 0x40)
        nXcr = _xgetbv(0);
    else if (nFeatures & 2)
        nXcr = 3;
    for (const CpuidFeature_1412C6850* p = g_00000001416D3150; p != g_00000001416D3150 + 9; ++p)
    {
        if (p->nLeaf > nMaxLeaf)
            continue;
        if (p->nLeaf == 7 && p->nSubleaf > nMaxSubleaf)
            continue;
        if (p->nLeaf != nLastLeaf || p->nSubleaf != nLastSubleaf)
        {
            nLastSubleaf = p->nSubleaf;
            nLastLeaf = p->nLeaf;
            __cpuidex(aRegs, nLastLeaf, nLastSubleaf);
        }
        if (p->nXcrBit >= 0 && !(nXcr & (1ull << (unsigned char)p->nXcrBit)))
            continue;
        if (!(aRegs[p->nRegister] & (1 << p->nBit)))
            continue;
        nResult |= 1u << p->nResultBit;
    }
    return nResult;
}
