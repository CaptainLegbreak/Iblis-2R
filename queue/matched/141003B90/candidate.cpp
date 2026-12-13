extern "C" int abs(int nValue);
#pragma intrinsic(abs)

struct Entry_141003B90
{
    int nValue;                     // 0x00
    int n04;                        // 0x04
    int n08;                        // 0x08
};

extern int g_0000000141F64F2C;                  // 0x0000000141F64F2C
extern Entry_141003B90 g_0000000141D26A58[];    // 0x0000000141D26A58

void sub_0000000141003820(void* pArg1, void* pArg2, int nIndex, float fScale);   // 0x0000000141003820

// 0x0000000141003B90
void sub_0000000141003B90(void* pArg1, void* pArg2)
{
    sub_0000000141003820(pArg1, pArg2, abs(g_0000000141D26A58[g_0000000141F64F2C].nValue) - 1, 1.0f);
}
