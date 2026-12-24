extern "C" __declspec(dllimport) int __stdcall IsProcessorFeaturePresent(unsigned long nProcessorFeature);

struct FeatureBit_141241C80
{
    signed char nBit;                       // 0x00
    unsigned char nFeature;                 // 0x01
};

struct CpuFlags_141241C80
{
    unsigned int nFlags;                    // 0x00
    unsigned int nUnused;                   // 0x04
};

extern const FeatureBit_141241C80 g_0000000141709220[];   // 0x0000000141709220
unsigned int sub_0000000141241D00(unsigned int nFeatures);   // 0x0000000141241D00

// Collects the processor features the table names (SSE as bit 1, XSAVE as bit 6) and combines them with the CPUID
// check. The parameter is unused; it moves the result into rdx's home slot as in the original.
// 0x0000000141241C80
CpuFlags_141241C80 sub_0000000141241C80(void* pUnused)
{
    unsigned int nFeatures = 0;
    unsigned int i = 0;
    do
    {
        if (IsProcessorFeaturePresent(g_0000000141709220[i].nFeature))
            nFeatures |= 1u << g_0000000141709220[i].nBit;
        ++i;
    } while (g_0000000141709220[i].nBit >= 0);
    CpuFlags_141241C80 tResult;
    tResult.nFlags = sub_0000000141241D00(nFeatures) | nFeatures | 7;
    return tResult;
}
