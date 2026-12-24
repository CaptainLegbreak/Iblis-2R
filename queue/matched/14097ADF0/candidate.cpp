struct Stream_14097ADF0
{
    unsigned char* pBase;                // 0x00
    unsigned long nSize;                 // 0x08
    unsigned long nPos;                  // 0x0C
};

struct Face_14097ADF0;
typedef int (*GotoTableFunc_14097ADF0)(Face_14097ADF0* pFace, unsigned long nTag, Stream_14097ADF0* pStream, unsigned long* pLength);

struct Face_14097ADF0
{
    char pad000[0x2A0];
    GotoTableFunc_14097ADF0 pfnGotoTable;   // 0x2A0
    char pad2A8[0x3EC - 0x2A8];
    unsigned long nHorzMetricsSize;      // 0x3EC
    unsigned long nVertMetricsSize;      // 0x3F0
    char pad3F4[0x480 - 0x3F4];
    unsigned long nHorzMetricsOffset;    // 0x480
    unsigned long nVertMetricsOffset;    // 0x484
};

// Finds the horizontal or vertical metrics table ('hmtx' / 'vmtx') and records its size and stream offset.
// 0x000000014097ADF0
int sub_000000014097ADF0(Face_14097ADF0* pFace, Stream_14097ADF0* pStream, unsigned char bVertical)
{
    unsigned long nTag;
    unsigned long* pTableOffset;
    unsigned long* pTableSize;
    unsigned long nTableSize;
    if (bVertical)
    {
        nTag = 0x766D7478;
        pTableOffset = &pFace->nVertMetricsOffset;
        pTableSize = &pFace->nVertMetricsSize;
    }
    else
    {
        nTag = 0x686D7478;
        pTableOffset = &pFace->nHorzMetricsOffset;
        pTableSize = &pFace->nHorzMetricsSize;
    }
    int nError = pFace->pfnGotoTable(pFace, nTag, pStream, &nTableSize);
    if (nError)
        goto Fail;
    *pTableSize = nTableSize;
    *pTableOffset = pStream->nPos;
Fail:
    return nError;
}
