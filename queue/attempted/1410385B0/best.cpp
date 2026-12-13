extern "C" int abs(int n);
#pragma intrinsic(abs)

struct sub_0000000141003B10_Row
{
    int nValue;     // 0x00: the signed axis this function reads (1-based)
    int nUnused04;  // 0x04
    int nUnused08;  // 0x08
};

struct Unk140950E60Quat
{
    float x, y, z, w;
};

struct Matrix_14104E650
{
    Unk140950E60Quat aRows[4];
};

typedef __declspec(align(16)) Matrix_14104E650 AlignedMatrix_14104E650;

extern int g_0000000141F64F2C;   // 0x0000000141F64F2C
extern sub_0000000141003B10_Row g_0000000141D26A50[];   // 0x0000000141D26A50
extern AlignedMatrix_14104E650 g_0000000142091C90;   // 0x0000000142091C90
// iblis: differs here the four 16-byte rows are read as one identity matrix, not as the store's header

void sub_0000000141035220(void* pFirst, void* pSecond, void* pThird, int nSize, float fScale, void* pTable);   // 0x0000000141035220

// Calls 0x141035220 with the identity row picked by the current row's signed axis (1-based), that row's
// offset ((axis + 4) * 16) and the axis sign as the scale.
// 0x00000001410385B0
void sub_00000001410385B0(void* pFirst, void* pSecond, void* pThird)
{
    sub_0000000141003B10_Row tRow = g_0000000141D26A50[g_0000000141F64F2C];
    int nSign = tRow.nValue < 0 ? -1 : 1;
    unsigned int nAxis = abs(tRow.nValue) - 1;
    sub_0000000141035220(pFirst, pSecond, pThird, (nAxis + 4) * 16, (float)nSign, &g_0000000142091C90.aRows[nAxis]);
}
