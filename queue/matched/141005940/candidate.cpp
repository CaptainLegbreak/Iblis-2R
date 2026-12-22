// Looks up the current row of a table and passes its step count and sign on.
extern "C" int abs(int n);
#pragma intrinsic(abs)

struct sub_0000000141003B10_Row
{
    int nValue;     // 0x00: the signed step this function reads
    int nUnused04;  // 0x04
    int nUnused08;  // 0x08
};

extern int g_0000000141F64F2C;   // 0x0000000141F64F2C
extern sub_0000000141003B10_Row g_0000000141D26A50[];   // 0x0000000141D26A50

void sub_0000000141003820(void* pArg1, void* pArg2, int nCount, float fScale);   // 0x0000000141003820

// 0x0000000141005940
void sub_0000000141005940(void* pArg1, void* pArg2)
{
    sub_0000000141003B10_Row tRow = g_0000000141D26A50[g_0000000141F64F2C];
    const int nStep = -(-tRow.nValue);   // the sibling functions negate the step once; here it is negated back
    sub_0000000141003820(pArg1, pArg2, abs(nStep) - 1, (float)(nStep < 0 ? -1 : 1));
}
