extern "C" int abs(int n);
#pragma intrinsic(abs)

void sub_0000000140FB0F50(void* pFirst, void* pSecond, void* pThird, int nSize, float fScale, void* pTable);   // 0x0000000140FB0F50

struct sub_0000000140F7F840_Row
{
    int nValue;     // 0x00
    int nUnused04;  // 0x04  here: the level, signed, the sign is the direction
    int nUnused08;  // 0x08
};

extern int g_0000000141E75CBC;   // 0x0000000141E75CBC
extern sub_0000000140F7F840_Row g_0000000141C37830[];   // 0x0000000141C37830
struct Store_140F46D30;
extern Store_140F46D30 g_0000000141FA2680;   // 0x0000000141FA2680

// Runs sub_0000000140FB0F50 with the size, reversed direction and table row picked by the level of the current row.
// 0x0000000140FB4360
void sub_0000000140FB4360(void* pFirst, void* pSecond, void* pThird)
{
    sub_0000000140F7F840_Row tRow = g_0000000141C37830[g_0000000141E75CBC];
    int nDirection = -tRow.nUnused04;
    int nLevel = abs(nDirection) - 1;
    sub_0000000140FB0F50(pFirst, pSecond, pThird, (nLevel + 4) << 4, (float)(nDirection < 0 ? -1 : 1),
        ((char*)&g_0000000141FA2680) + (unsigned int)nLevel * 16ull);
}
