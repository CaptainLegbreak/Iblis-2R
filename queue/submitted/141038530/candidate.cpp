extern "C" int abs(int n);
#pragma intrinsic(abs)

struct sub_0000000141003B10_Row
{
    int nValue;     // 0x00
    int nUnused04;  // 0x04
    int nUnused08;  // 0x08
};

struct Store_140FCB000
{
    unsigned char aUnknown00[0x30];
    unsigned char aItems[1];
};

extern int g_0000000141F64F2C;   // 0x0000000141F64F2C
extern sub_0000000141003B10_Row g_0000000141D26A50[];   // 0x0000000141D26A50
extern Store_140FCB000 g_0000000142091C90;   // 0x0000000142091C90

void sub_0000000141035220(void* pFirst, void* pSecond, void* pThird, int nSize, float fScale, void* pTable);   // 0x0000000141035220

// Looks up the current row and passes the negated value's step count, sign and slot on.
// 0x0000000141038530
void sub_0000000141038530(void* pFirst, void* pSecond, void* pThird)
{
    sub_0000000141003B10_Row tRow = g_0000000141D26A50[g_0000000141F64F2C];
    int nStep = -tRow.nValue;
    unsigned int nCount = abs(nStep) - 1;
    sub_0000000141035220(pFirst, pSecond, pThird, ((int)nCount + 4) * 16, (float)(nStep < 0 ? -1 : 1), (char*)&g_0000000142091C90 + (unsigned long long)nCount * 16);
}
