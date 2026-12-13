extern "C" int abs(int n);
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
#pragma intrinsic(abs)

struct sub_0000000141005940_Row
{
    int nValue;     // 0x00
    int nUnused04;  // 0x04
    int nUnused08;  // 0x08
};

struct sub_0000000141005940_Pair
{
    int nValue;
    int nUnused04;
};

extern int g_0000000141F64F2C;   // 0x0000000141F64F2C
extern sub_0000000141005940_Row g_0000000141D26A50[];   // 0x0000000141D26A50

void sub_0000000141003820(void* pArg1, void* pArg2, int nCount, float fScale);   // 0x0000000141003820

// 0x0000000141005940
void sub_0000000141005940(void* pArg1, void* pArg2)
{
    double dRaw = *reinterpret_cast<double*>(&g_0000000141D26A50[g_0000000141F64F2C]);
    sub_0000000141005940_Pair tPair = *reinterpret_cast<sub_0000000141005940_Pair*>(&dRaw);
    int nValue = tPair.nValue;
    sub_0000000141003820(pArg1, pArg2, abs(nValue) - 1, (float)(nValue < 0 ? -1 : 1));
}
