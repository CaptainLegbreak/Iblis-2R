extern "C" int abs(int n);
#pragma intrinsic(abs)

struct sub_0000000140F7F840_Row
{
    int nValue;     // 0x00
    int nUnused04;  // 0x04
    int nUnused08;  // 0x08
};

struct Store_140F46D30
{
    unsigned char aUnknown00[0x30];
    unsigned char aItems[1];
};

extern int g_0000000141E75CBC;   // 0x0000000141E75CBC
extern sub_0000000140F7F840_Row g_0000000141C37830[];   // 0x0000000141C37830
extern Store_140F46D30 g_0000000141FA2680;   // 0x0000000141FA2680

void sub_0000000140FB0F50(void* pFirst, void* pSecond, void* pThird, int nSize, float fScale, void* pTable);   // 0x0000000140FB0F50

// Looks up the current row and passes the negated value's step count, sign and slot on.
// 0x0000000140FB4260
void sub_0000000140FB4260(void* pFirst, void* pSecond, void* pThird)
{
    sub_0000000140F7F840_Row tRow = g_0000000141C37830[g_0000000141E75CBC];
    int nStep = -tRow.nValue;
    unsigned int nCount = abs(nStep) - 1;
    sub_0000000140FB0F50(pFirst, pSecond, pThird, ((int)nCount + 4) * 16, (float)(nStep < 0 ? -1 : 1), (char*)&g_0000000141FA2680 + (unsigned long long)nCount * 16);
}
