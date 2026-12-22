struct sub_0000000141003B10_Row
{
    int aValues[3];                     // 0x00

    int Get(int nColumn) const { return aValues[nColumn]; }
};

struct Entry_1410387D0
{
    char aData[0x10];
};

extern int g_0000000141F64F2C;   // 0x0000000141F64F2C
extern sub_0000000141003B10_Row g_0000000141D26A50[];   // 0x0000000141D26A50
extern Entry_1410387D0 g_0000000142091C90[];   // 0x0000000142091C90
// iblis: differs read here as a table of 16-byte entries indexed by the row value

void sub_0000000141035220(void* pFirst, void* pSecond, void* pThird, int nSize, float fScale, void* pTable);   // 0x0000000141035220

extern "C" int __cdecl abs(int nValue);
#pragma intrinsic(abs)

// 0x00000001410387D0
void sub_00000001410387D0(void* pFirst, void* pSecond, void* pThird)
{
    sub_0000000141003B10_Row tRow = g_0000000141D26A50[g_0000000141F64F2C];
    int nValue = -tRow.Get(2);
    int nSign = nValue < 0 ? -1 : 1;
    unsigned int nIndex = abs(nValue) - 1;
    sub_0000000141035220(pFirst, pSecond, pThird, (nIndex + 4) * 16, static_cast<float>(nSign), &g_0000000142091C90[nIndex]);
}
