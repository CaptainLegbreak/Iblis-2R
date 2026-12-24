// Looks up the current row of a table and passes its step count and its sign on.
extern "C" int abs(int n);
#pragma intrinsic(abs)

struct sub_0000000140F7F840_Row
{
    int nValue;     // 0x00
    int nUnused04;  // 0x04: the signed step this function reads
    int nUnused08;  // 0x08
};

extern int g_0000000141E75CBC;   // 0x0000000141E75CBC
extern sub_0000000140F7F840_Row g_0000000141C37830[];   // 0x0000000141C37830

void sub_0000000140F7F550(void* pArg1, void* pArg2, int nCount, float fScale);   // 0x0000000140F7F550

// 0x0000000140F81730
void sub_0000000140F81730(void* pArg1, void* pArg2)
{
    sub_0000000140F7F840_Row tRow = g_0000000141C37830[g_0000000141E75CBC];
    sub_0000000140F7F550(pArg1, pArg2, abs(tRow.nUnused04) - 1, (float)(tRow.nUnused04 < 0 ? -1 : 1));
}
