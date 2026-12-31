struct Stream_14104B850
{
    const char* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};
struct Source_14104B850
{
    const char* pPositions;                 // 0x00
    unsigned int nStride;                   // 0x08
    Stream_14104B850 tColors;               // 0x10
    const char* pIndices;                   // 0x20
    unsigned int nStep;                     // 0x28
};
typedef void Read_14104B850(const Source_14104B850& tSource);
struct Reader_14104B850
{
    const Source_14104B850* pSource;        // 0x00
    Read_14104B850* pfnRead;                // 0x08
};
struct Output_14104B850;
extern Read_14104B850* g_00000001415EAA50[8];   // 0x00000001415EAA50
void sub_0000000140FD11A0(Output_14104B850* pOutput, unsigned int nTriangles, const Reader_14104B850& tReader);   // 0x0000000140FD11A0
// The readers: without colors or not, then for aligned positions or not, then for 4-byte indices or not.
// Hands on the triangles of a list or a strip, with the reader that fits the size of the indices, the layout of the positions and
// whether there are colors.
// 0x000000014104B850
void sub_000000014104B850(Output_14104B850* pOutput, unsigned int nTopology, unsigned int nIndexSize, unsigned int nIndices, const char* pIndices, const Stream_14104B850& tPositions, const Stream_14104B850& tColors)
{
    const unsigned int nTriangles = nTopology == 1 ? nIndices / 3 : nIndices - 2;
    const unsigned int nStep = nTopology == 1 ? nIndexSize * 3 : nIndexSize;
    const unsigned int bFour = nIndexSize == 4;
    const unsigned int bAligned = (((unsigned long long)tPositions.pData & 15) == 0) & (tPositions.nStride == 16);
    const unsigned int bPlain = !(tColors.pData && tColors.nCount);
    const Source_14104B850 tSource = { tPositions.pData, tPositions.nStride, tColors, pIndices, nStep };
    Reader_14104B850 tReader;
    Read_14104B850* const* const ppPlain = &g_00000001415EAA50[bPlain];
    tReader.pfnRead = (&ppPlain[bAligned * 2])[bFour * 4];
    tReader.pSource = &tSource;
    sub_0000000140FD11A0(pOutput, nTriangles, tReader);
}
