struct sub_0000000140F7F840_Row
{
    int nValue;
    int nUnused04;
    int nUnused08;
};
struct RowHead1410059A0
{
    int nValue;
    int nCount;
};
extern int g_0000000141E75CBC;   // 0x0000000141E75CBC
extern sub_0000000140F7F840_Row g_0000000141C37830[];   // 0x0000000141C37830
void sub_0000000140F7F550(void* pArg1, void* pArg2, int nCount, float fScale);   // 0x0000000140F7F550

// Reads the current row's signed count: its size less one, and its sign (negated) as the scale.
// 0x0000000140F816D0
void sub_0000000140F816D0(void* pArg1, void* pArg2)
{
    sub_0000000140F7F840_Row Row = g_0000000141C37830[g_0000000141E75CBC];
    int nCount = -Row.nUnused04;
    int nSign = nCount < 0 ? -1 : 1;
    sub_0000000140F7F550(pArg1, pArg2, (nCount < 0 ? -nCount : nCount) - 1, (float)nSign);
}
