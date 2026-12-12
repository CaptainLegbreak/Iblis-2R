extern "C" int abs(int n);
#pragma intrinsic(abs)

struct Row_141005AB0
{
    int n00;
    int n04;
    int nValue;
};

struct __declspec(align(16)) Step_141005AB0
{
    int nCount;
    float fScale;
    Step_141005AB0(int nValue) : nCount(abs(nValue) - 1), fScale((float)(nValue < 0 ? -1 : 1)) {}
};

extern int g_0000000141F64F2C;   // 0x0000000141F64F2C
extern Row_141005AB0 g_0000000141D26A50[];   // 0x0000000141D26A50

void sub_0000000141003820(void* pArg1, void* pArg2, int nCount, float fScale);   // 0x0000000141003820

// 0x0000000141005AB0
void sub_0000000141005AB0(void* pArg1, void* pArg2)
{
    Step_141005AB0 tStep(-g_0000000141D26A50[g_0000000141F64F2C].nValue);
    sub_0000000141003820(pArg1, pArg2, tStep.nCount, tStep.fScale);
}
