extern "C" int abs(int n);
#pragma intrinsic(abs)

struct Point_1410058E0
{
    float fX;       // 0x00
    float fY;       // 0x04
};
struct sub_00000014100F040_Row
{
    int nValue0;    // 0x00
    int nValue1;    // 0x04
    int nValue2;    // 0x08
};

extern int g_0000000141F64F2C;   // 0x0000000141F64F2C
extern sub_00000014100F040_Row g_0000000141D26A50[];   // 0x0000000141D26A50

void sub_0000000141003820(void* pArg1, void* pArg2, int nCount, float fScale);   // 0x0000000141003820

// 0x00000001410058E0
void sub_00000001410058E0(void* pArg1, void* pArg2)
{
    Point_1410058E0 point = *(Point_1410058E0*)&g_0000000141D26A50[g_0000000141F64F2C];
    int nValue = -*(int*)&point.fX;
    sub_0000000141003820(pArg1, pArg2, abs(nValue) - 1, (float)(nValue < 0 ? -1 : 1));
}
