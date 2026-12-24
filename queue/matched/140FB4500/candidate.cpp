struct sub_0000000140F7F840_Row
{
    int aValues[3];                     // 0x00

    int Get(int nColumn) const { return aValues[nColumn]; }
};

struct Entry_140FB4500
{
    char aData[0x10];
};

extern int g_0000000141E75CBC;   // 0x0000000141E75CBC
extern sub_0000000140F7F840_Row g_0000000141C37830[];   // 0x0000000141C37830
extern Entry_140FB4500 g_0000000141FA2680[];   // 0x0000000141FA2680
// iblis: differs read here as a table of 16-byte entries indexed by the row value

void sub_0000000140FB0F50(void* pFirst, void* pSecond, void* pThird, int nSize, float fScale, void* pTable);   // 0x0000000140FB0F50

extern "C" int __cdecl abs(int nValue);
#pragma intrinsic(abs)

// 0x0000000140FB4500
void sub_0000000140FB4500(void* pFirst, void* pSecond, void* pThird)
{
    sub_0000000140F7F840_Row tRow = g_0000000141C37830[g_0000000141E75CBC];
    int nValue = -tRow.Get(2);
    int nSign = nValue < 0 ? -1 : 1;
    unsigned int nIndex = abs(nValue) - 1;
    sub_0000000140FB0F50(pFirst, pSecond, pThird, (nIndex + 4) * 16, static_cast<float>(nSign), &g_0000000141FA2680[nIndex]);
}
