void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Manifest_140AC5EF0
{
    char pad00[0x10];
    const unsigned char* pData;             // 0x10
    char pad18[7];
    unsigned char nIndexSize;               // 0x1F
    char pad20[0x10];
    unsigned int nEntries;                  // 0x30
};
bool sub_0000000140AC6A60(Manifest_140AC5EF0* pManifest, unsigned int nIndex, void* pOut);   // 0x0000000140AC6A60

// Reads the big-endian file index of a file entry and looks it up.
// 0x0000000140AC5EF0
bool sub_0000000140AC5EF0(Manifest_140AC5EF0* pManifest, unsigned int nOffset, void* pOut)
{
    if ((unsigned char)(nOffset >> 31))
        return false;
    unsigned int nIndex = 0xFFFFFFFF;
    const unsigned char* pEntry = pManifest->pData + pManifest->nEntries + nOffset;
    if (*pEntry != 1)
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Encountered unsupported file type in file manifest: %u", *pEntry);
        return false;
    }
    const unsigned char* p = pEntry + 9;
    switch (pManifest->nIndexSize)
    {
    case 1:
        nIndex = p[0];
        break;
    case 2:
        nIndex = (p[0] << 8) | p[1];
        break;
    case 3:
        nIndex = (((p[0] << 8) | p[1]) << 8) | p[2];
        break;
    case 4:
        nIndex = (((((p[0] << 8) | p[1]) << 8) | p[2]) << 8) | p[3];
        break;
    }
    if (!sub_0000000140AC6A60(pManifest, nIndex, pOut))
        return false;
    return true;
}
