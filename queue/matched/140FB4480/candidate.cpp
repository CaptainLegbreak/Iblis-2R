// Calls 0x140FB0F50 for the current row of a table: the row's signed value picks the table entry (by magnitude), the
// size ((|value| + 3) * 16) and the scale (its sign).
extern "C" int abs(int n);
#pragma intrinsic(abs)

struct sub_0000000140F7F840_Row
{
    int aValues[3];

    int Get(int nColumn) const { return aValues[nColumn]; }
};

struct sub_0000000140FB4480_Entry
{
    char aData[0x10];
};

extern int g_0000000141E75CBC;   // 0x0000000141E75CBC
extern sub_0000000140F7F840_Row g_0000000141C37830[];   // 0x0000000141C37830
extern sub_0000000140FB4480_Entry g_0000000141FA2680[];   // 0x0000000141FA2680
// iblis: differs this unit's own view of the types; same registers and sizes

void sub_0000000140FB0F50(void* pFirst, void* pSecond, void* pThird, int nSize, float fScale, void* pTable);   // 0x0000000140FB0F50

// 0x0000000140FB4480
void sub_0000000140FB4480(void* pFirst, void* pSecond, void* pThird)
{
    sub_0000000140F7F840_Row tRow = g_0000000141C37830[g_0000000141E75CBC];
    int nValue = tRow.Get(2);
    unsigned int nIndex = abs(nValue) - 1;
    sub_0000000140FB0F50(pFirst, pSecond, pThird, (nIndex + 4) * 16, (float)(nValue < 0 ? -1 : 1), &g_0000000141FA2680[nIndex]);
}
