// 0x00000001403E5660  D2Common\src\DataTbls\HoradricCube.cpp (by Iblis-Codex)
// Based on Iblis-Codex DATATBLS_CubeMainInputLinker: parses a cube Input field into the record's item nOffset. D2R adds
// the parser context (first argument) and hands the parser the row and the offset for its error reports.

struct D2CubeInputItem
{
    unsigned char aData[8];
};

struct D2CubeMainTxt
{
    unsigned char bEnabled;                          // +0x00
    unsigned char nDifficulty;                       // +0x01
    unsigned char nClass;                            // +0x02
    char _unk0x03[0xB];
    unsigned short wOp;                              // +0x0E
    char _unk0x10[0x14 - 0x10];
    D2CubeInputItem pInputItem[1];                                          // +0x14
};

int sub_00000001403E56A0(void* pContext, D2CubeInputItem* pItem, char* pSrc, int nTxtRow, int nOffset);   // 0x00000001403E56A0

// 0x00000001403E5660
void DATATBLS_CubeMainInputLinker(void* pContext, char* pSrc, void* pRecord, int nOffset, int nPosition, int nTxtRow)
{
    if (pRecord && pSrc && *pSrc)
        sub_00000001403E56A0(pContext, &((D2CubeMainTxt*)pRecord)->pInputItem[nOffset], pSrc, nTxtRow, nOffset);
}
