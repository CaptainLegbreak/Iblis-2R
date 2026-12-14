// Calls 0x141035220 for the current row of a table: the row's signed value picks the table entry (by magnitude), the
// size ((|value| + 3) * 16) and the scale (its sign).
extern "C" int abs(int n);
#pragma intrinsic(abs)

struct sub_0000000141038750_Row
{
    int nUnused00;  // 0x00
    int nUnused04;  // 0x04
    int nValue;     // 0x08
};

struct sub_0000000141038750_Entry
{
    char aData[0x10];
};

extern int g_0000000141F64F2C;   // 0x0000000141F64F2C
extern sub_0000000141038750_Row g_0000000141D26A50[];   // 0x0000000141D26A50
extern sub_0000000141038750_Entry g_0000000142091C90[];   // 0x0000000142091C90

void sub_0000000141035220(void* pFirst, void* pSecond, void* pThird, int nSize, float fScale, void* pTable);   // 0x0000000141035220

// 0x0000000141038750
void sub_0000000141038750(void* pFirst, void* pSecond, void* pThird)
{
    int nValue = g_0000000141D26A50[g_0000000141F64F2C].nValue;
    unsigned int nIndex = abs(nValue) - 1;
    sub_0000000141035220(pFirst, pSecond, pThird, (nIndex + 4) * 16, (float)(nValue < 0 ? -1 : 1), &g_0000000142091C90[nIndex]);
}
