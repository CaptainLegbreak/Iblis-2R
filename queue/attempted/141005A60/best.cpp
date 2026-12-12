extern "C" int abs(int nValue);

struct Entry_141005A60
{
    int n0;       // 0x00
    int n4;       // 0x04
    int nValue;   // 0x08
};

extern Entry_141005A60 g_0000000141D26A50[];   // 0x0000000141D26A50
extern int g_0000000141F64F2C;   // 0x0000000141F64F2C

void sub_0000000141003820(void* pFirst, void* pSecond, int nIndex, float fSign, void* pExtra);   // 0x0000000141003820

// 0x0000000141005A60
void sub_0000000141005A60(void* pFirst, void* pSecond, void* p3, void* p4, void* pExtra)
{
    int nValue = g_0000000141D26A50[g_0000000141F64F2C].nValue;
    sub_0000000141003820(pFirst, pSecond, abs(nValue) - 1, (float)(nValue < 0 ? -1 : 1), pExtra);
}
