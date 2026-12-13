// Calls 0x141035220 with the unit axis row of the identity matrix chosen by the current mode's nValue0 (1-based, sign
// ignored), that axis' offset ((axis + 4) * 16) and scale 1.0.
extern "C" int abs(int n);
#pragma intrinsic(abs)

struct sub_0000000141035350_Row
{
    int nValue0;    // 0x00
    int nValue1;    // 0x04
    int nValue2;    // 0x08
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
extern sub_0000000141035350_Row g_0000000141D26A50[];   // 0x0000000141D26A50
extern AlignedMatrix_14104E650 g_0000000142091C90;   // 0x0000000142091C90
// iblis: differs here the four 16-byte rows are read as one identity matrix, not as the store's header

void sub_0000000141035220(void* pFirst, void* pSecond, void* pThird, int nSize, float fScale, void* pTable);   // 0x0000000141035220

// 0x0000000141035350
void sub_0000000141035350(void* pFirst, void* pSecond, void* pThird)
{
    float fScale = 1.0f;
    unsigned int nAxis = abs(g_0000000141D26A50[g_0000000141F64F2C].nValue0) - 1;
    sub_0000000141035220(pFirst, pSecond, pThird, (nAxis + 4) * 16, fScale, &g_0000000142091C90.aRows[nAxis]);
}
