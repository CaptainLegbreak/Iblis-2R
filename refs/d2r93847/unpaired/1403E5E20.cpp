// 0x00000001403E5E20  D2Common\src\DataTbls\HoradricCube.cpp (by Iblis-Codex)
// Based on Iblis-Codex DATATBLS_CubeMainOutputLinker: parses a cube Output field into the record's item nOffset. D2R adds
// the parser context (first argument) and hands the parser the row and the offset for its error reports.

struct D2CubeOutputItem
{
    unsigned char aData[0x59];
};

struct D2CubeMainTxt
{
    unsigned char bEnabled;                          // +0x00
    unsigned char nDifficulty;                       // +0x01
    unsigned char nClass;                            // +0x02
    char _unk0x03[0xB];
    unsigned short wOp;                              // +0x0E
    char _unk0x10[0x4C - 0x10];
    D2CubeOutputItem pOutputItem[1];                                          // +0x4C
};

int sub_00000001403E5E60(void* pContext, D2CubeOutputItem* pItem, char* pSrc, int nTxtRow, int nOffset);   // 0x00000001403E5E60

// 0x00000001403E5E20
void DATATBLS_CubeMainOutputLinker(void* pContext, char* pSrc, void* pRecord, int nOffset, int nPosition, int nTxtRow)
{
    if (pRecord && pSrc && *pSrc)
        sub_00000001403E5E60(pContext, &((D2CubeMainTxt*)pRecord)->pOutputItem[nOffset], pSrc, nTxtRow, nOffset);
}
