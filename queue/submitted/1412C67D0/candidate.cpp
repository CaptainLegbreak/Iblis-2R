extern "C" __declspec(dllimport) int __stdcall IsProcessorFeaturePresent(unsigned long nProcessorFeature);

struct FeatureBit_1412C67D0
{
    signed char nBit;                       // 0x00
    unsigned char nFeature;                 // 0x01
};

struct CpuFlags_1412C67D0
{
    unsigned int nFlags;                    // 0x00
    unsigned int nUnused;                   // 0x04
};

extern const FeatureBit_1412C67D0 g_00000001417F6850[];   // 0x00000001417F6850
unsigned int sub_00000001412C6850(unsigned int nFeatures);   // 0x00000001412C6850

// Collects the processor features the table names (SSE as bit 1, XSAVE as bit 6) and combines them with the CPUID
// check. The parameter is unused; it moves the result into rdx's home slot as in the original.
// 0x00000001412C67D0
CpuFlags_1412C67D0 sub_00000001412C67D0(void* pUnused)
{
    unsigned int nFeatures = 0;
    unsigned int i = 0;
    do
    {
        if (IsProcessorFeaturePresent(g_00000001417F6850[i].nFeature))
            nFeatures |= 1u << g_00000001417F6850[i].nBit;
        ++i;
    } while (g_00000001417F6850[i].nBit >= 0);
    CpuFlags_1412C67D0 tResult;
    tResult.nFlags = sub_00000001412C6850(nFeatures) | nFeatures | 7;
    return tResult;
}
