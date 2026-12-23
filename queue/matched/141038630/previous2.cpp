extern "C" int abs(int n);
#pragma intrinsic(abs)

void sub_0000000141035220(void* pFirst, void* pSecond, void* pThird, int nSize, float fScale, void* pTable);   // 0x0000000141035220

struct sub_0000000141003B10_Row
{
    int nValue;     // 0x00
    int nUnused04;  // 0x04  here: the level, signed, the sign is the direction
    int nUnused08;  // 0x08
};

extern int g_0000000141F64F2C;   // 0x0000000141F64F2C
extern sub_0000000141003B10_Row g_0000000141D26A50[];   // 0x0000000141D26A50
struct Store_140FCB000;
extern Store_140FCB000 g_0000000142091C90;   // 0x0000000142091C90
// iblis: differs read here as a table of 16-byte entries; the tree already declares it two ways (Store_140FCB000, AlignedMatrix_14104E650)

// Runs sub_0000000141035220 with the size, reversed direction and table row picked by the level of the current row.
// 0x0000000141038630
void sub_0000000141038630(void* pFirst, void* pSecond, void* pThird)
{
    sub_0000000141003B10_Row tRow = g_0000000141D26A50[g_0000000141F64F2C];
    int nDirection = -tRow.nUnused04;
    int nLevel = abs(nDirection) - 1;
    sub_0000000141035220(pFirst, pSecond, pThird, (nLevel + 4) << 4, (float)(nDirection < 0 ? -1 : 1),
        ((char*)&g_0000000142091C90) + (unsigned int)nLevel * 16ull);
}
