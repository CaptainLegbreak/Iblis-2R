// Level-warp row: looks up the warp index (0x1403DAAD0) and passes it with the data set and the last argument to
// the lvlwarp row getter 0x14032C980. Written from the disassembly.

int sub_00000001403DAAD0(unsigned char nDataSet, int nFirst, int nSecond, unsigned char nDirection);   // 0x00000001403DAAD0
void* sub_000000014032C980(unsigned char nDataSet, int nIndex, unsigned char nDirection);   // 0x000000014032C980

// 0x00000001403DA970
void* sub_00000001403DA970(unsigned char nDataSet, int nFirst, int nSecond, unsigned char nDirection)
{
    return sub_000000014032C980(nDataSet, sub_00000001403DAAD0(nDataSet, nFirst, nSecond, nDirection), nDirection);
}
