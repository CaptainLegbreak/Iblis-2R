// 0x0000000140F7F880  calls 0x140F7F550 with a count from the current row of a table

extern "C" int abs(int n);
#pragma intrinsic(abs)

struct sub_0000000140F7F880_Row
{
    int nValue;     // 0x00
    int nUnused04;  // 0x04
    int nUnused08;  // 0x08
};

extern int g_0000000141E75CBC;   // 0x0000000141E75CBC
extern sub_0000000140F7F880_Row g_0000000141C37834[];   // 0x0000000141C37834

void sub_0000000140F7F550(void* pArg1, void* pArg2, int nCount, float fScale);   // 0x0000000140F7F550

// 0x0000000140F7F880
void sub_0000000140F7F880(void* pArg1, void* pArg2)
{
    sub_0000000140F7F550(pArg1, pArg2, abs(g_0000000141C37834[g_0000000141E75CBC].nValue) - 1, 1.0f);
}
