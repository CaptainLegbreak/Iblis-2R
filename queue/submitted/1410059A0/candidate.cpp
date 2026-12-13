struct sub_0000000141003B10_Row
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
extern int g_0000000141F64F2C;   // 0x0000000141F64F2C
extern sub_0000000141003B10_Row g_0000000141D26A50[];   // 0x0000000141D26A50
void sub_0000000141003820(void* pArg1, void* pArg2, int nCount, float fScale);   // 0x0000000141003820

// Reads the current row's signed count: its size less one, and its sign (negated) as the scale.
// 0x00000001410059A0
void sub_00000001410059A0(void* pArg1, void* pArg2)
{
    sub_0000000141003B10_Row Row = g_0000000141D26A50[g_0000000141F64F2C];
    int nCount = -Row.nUnused04;
    int nSign = nCount < 0 ? -1 : 1;
    sub_0000000141003820(pArg1, pArg2, (nCount < 0 ? -nCount : nCount) - 1, (float)nSign);
}
