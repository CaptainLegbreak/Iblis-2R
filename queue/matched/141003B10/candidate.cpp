// 0x0000000141003B10  calls 0x141003820 with a count from the current row of a table

extern "C" int abs(int n);
#pragma intrinsic(abs)

struct sub_0000000141003B10_Row
{
    int nValue;     // 0x00
    int nUnused04;  // 0x04
    int nUnused08;  // 0x08
};

extern int g_0000000141F64F2C;   // 0x0000000141F64F2C
extern sub_0000000141003B10_Row g_0000000141D26A50[];   // 0x0000000141D26A50

void sub_0000000141003820(void* pArg1, void* pArg2, int nCount, float fScale);   // 0x0000000141003820

// 0x0000000141003B10
void sub_0000000141003B10(void* pArg1, void* pArg2)
{
    sub_0000000141003820(pArg1, pArg2, abs(g_0000000141D26A50[g_0000000141F64F2C].nValue) - 1, 1.0f);
}
