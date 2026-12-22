void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Key_0000000140B4FF00
{
    unsigned long long nLow;
    unsigned long long nHigh;
};
extern const Key_0000000140B4FF00 g_00000001416A74A8;   // 0x00000001416A74A8

static __forceinline bool IsSameKey_140B4FB90(const Key_0000000140B4FF00& tA, const Key_0000000140B4FF00& tB)
{
    return tA.nLow == tB.nLow && tA.nHigh == tB.nHigh;
}

struct List_140B4FB90
{
    char pad00[0x10];
    unsigned int nKeys;                     // 0x10
    char pad14[0x14];
    unsigned int nSizes;                    // 0x28
    char pad2C[4];
};
struct CdnConfig_140B4FB90
{
    List_140B4FB90 tArchives;               // 0x00
    List_140B4FB90 tPatchArchives;          // 0x30
    char pad60[0x30];
    Key_0000000140B4FF00 tFileIndex;               // 0x90
    unsigned long long nFileIndexSize;      // 0xA0
    Key_0000000140B4FF00 tPatchFileIndex;          // 0xA8
    unsigned long long nPatchFileIndexSize; // 0xB8
};
struct Loader_140B4FB90
{
    void* pVtbl;
    CdnConfig_140B4FB90* pConfig;           // 0x08
};

// Checks the CDN config: archive and patch-archive key and size counts must agree, and an index size needs its key.
// 0x0000000140B4FB90
bool sub_0000000140B4FB90(Loader_140B4FB90* pThis)
{
    CdnConfig_140B4FB90* pConfig = pThis->pConfig;
    if (pConfig->tArchives.nSizes && pConfig->tArchives.nSizes != pConfig->tArchives.nKeys)
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Invalid CDN config. Archive keys and sizes are mismatched. Got %u keys and %u sizes.", pConfig->tArchives.nKeys, pConfig->tArchives.nSizes);
        return false;
    }
    if (pConfig->tPatchArchives.nSizes && pConfig->tPatchArchives.nSizes != pConfig->tPatchArchives.nKeys)
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Invalid CDN config. Patch archive keys and sizes are mismatched. Got %u keys and %u sizes.", pConfig->tPatchArchives.nKeys, pConfig->tPatchArchives.nSizes);
        return false;
    }
    if (pConfig->nFileIndexSize && IsSameKey_140B4FB90(pConfig->tFileIndex, g_00000001416A74A8))
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Invalid CDN config. File index key is missing, but size was specified.");
        return false;
    }
    if (pConfig->nPatchFileIndexSize && IsSameKey_140B4FB90(pConfig->tPatchFileIndex, g_00000001416A74A8))
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Invalid CDN config. Patch file index key is missing, but size was specified.");
        return false;
    }
    return true;
}
