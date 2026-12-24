// Calls 0x140FB0F50 with the unit axis row of the identity matrix chosen by the current mode's nValue0 (1-based, sign
// ignored), that axis' offset ((axis + 4) * 16) and scale 1.0.
extern "C" int abs(int n);
#pragma intrinsic(abs)

struct sub_0000000140FB1080_Row
{
    int nValue0;    // 0x00
    int nValue1;    // 0x04
    int nValue2;    // 0x08
};

struct Unk1408DF570Quat
{
    float x, y, z, w;
};

struct Matrix_140FCA380
{
    Unk1408DF570Quat aRows[4];
};

typedef __declspec(align(16)) Matrix_140FCA380 AlignedMatrix_140FCA380;

extern int g_0000000141E75CBC;   // 0x0000000141E75CBC
extern sub_0000000140FB1080_Row g_0000000141C37830[];   // 0x0000000141C37830
extern AlignedMatrix_140FCA380 g_0000000141FA2680;   // 0x0000000141FA2680
// iblis: differs here the four 16-byte rows are read as one identity matrix, not as the store's header

void sub_0000000140FB0F50(void* pFirst, void* pSecond, void* pThird, int nSize, float fScale, void* pTable);   // 0x0000000140FB0F50

// 0x0000000140FB1080
void sub_0000000140FB1080(void* pFirst, void* pSecond, void* pThird)
{
    float fScale = 1.0f;
    unsigned int nAxis = abs(g_0000000141C37830[g_0000000141E75CBC].nValue0) - 1;
    sub_0000000140FB0F50(pFirst, pSecond, pThird, (nAxis + 4) * 16, fScale, &g_0000000141FA2680.aRows[nAxis]);
}
