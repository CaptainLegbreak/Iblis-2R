extern "C" int abs(int n);
#pragma intrinsic(abs)

struct sub_0000000140F7F840_Row
{
    int nValue0;    // 0x00
    int nUnused04;    // 0x04
    int nUnused08;    // 0x08
};

typedef void (*sub_0000000140F8ACD0_Handler)(void* pArg1, void* pArg2, bool bNegative);

extern int g_0000000141E75CBC;   // 0x0000000141E75CBC
extern sub_0000000140F7F840_Row g_0000000141C37830[];   // 0x0000000141C37830
extern sub_0000000140F8ACD0_Handler g_00000001415E78D0[];   // 0x00000001415E78D0

// 0x0000000140F8AD70
void sub_0000000140F8AD70(void* pArg1, void* pArg2)
{
    int nValue = g_0000000141C37830[g_0000000141E75CBC].nUnused08;
    g_00000001415E78D0[abs(nValue)](pArg1, pArg2, nValue < 0);
}
