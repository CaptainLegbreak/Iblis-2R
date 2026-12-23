// Calls 0x141035220 for the current row of a table: the row's signed value picks the table entry (by magnitude), the
// size ((|value| + 3) * 16) and the scale (its sign).
extern "C" int abs(int n);
#pragma intrinsic(abs)

struct sub_0000000141038750_Row
{
    int aValues[3];

    int Get(int nColumn) const { return aValues[nColumn]; }
};

struct sub_0000000141038750_Entry
{
    char aData[0x10];
};

extern int g_0000000141F64F2C;   // 0x0000000141F64F2C
extern sub_0000000141038750_Row g_0000000141D26A50[];   // 0x0000000141D26A50
// iblis: differs this unit's own view of the types; same registers and sizes
extern sub_0000000141038750_Entry g_0000000142091C90[];   // 0x0000000142091C90
// iblis: differs this unit's own view of the types; same registers and sizes

void sub_0000000141035220(void* pFirst, void* pSecond, void* pThird, int nSize, float fScale, void* pTable);   // 0x0000000141035220

// 0x0000000141038750
void sub_0000000141038750(void* pFirst, void* pSecond, void* pThird)
{
    sub_0000000141038750_Row tRow = g_0000000141D26A50[g_0000000141F64F2C];
    int nValue = tRow.Get(2);
    unsigned int nIndex = abs(nValue) - 1;
    sub_0000000141035220(pFirst, pSecond, pThird, (nIndex + 4) * 16, (float)(nValue < 0 ? -1 : 1), &g_0000000142091C90[nIndex]);
}
