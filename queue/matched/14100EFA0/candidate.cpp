extern "C" int abs(int n);
#pragma intrinsic(abs)

struct sub_000000014100EFA0_Row
{
    int nValue0;    // 0x00
    int nValue1;    // 0x04
    int nValue2;    // 0x08
};

typedef void (*sub_000000014100EFA0_Handler)(void* pArg1, void* pArg2, bool bNegative);

extern int g_0000000141F64F2C;   // 0x0000000141F64F2C
extern sub_000000014100EFA0_Row g_0000000141D26A50[];   // 0x0000000141D26A50
extern sub_000000014100EFA0_Handler g_00000001416CFE40[];   // 0x00000001416CFE40

// 0x000000014100EFA0
void sub_000000014100EFA0(void* pArg1, void* pArg2)
{
    int nValue = g_0000000141D26A50[g_0000000141F64F2C].nValue0;
    g_00000001416CFE40[abs(nValue)](pArg1, pArg2, nValue < 0);
}
