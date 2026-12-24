extern "C" int abs(int nValue);
#pragma intrinsic(abs)

struct Entry_140F7F8C0
{
    int nValue;                     // 0x00
    int n04;                        // 0x04
    int n08;                        // 0x08
};

extern int g_0000000141E75CBC;                  // 0x0000000141E75CBC
extern Entry_140F7F8C0 g_0000000141C37838[];    // 0x0000000141C37838

void sub_0000000140F7F550(void* pArg1, void* pArg2, int nIndex, float fScale);   // 0x0000000140F7F550

// 0x0000000140F7F8C0
void sub_0000000140F7F8C0(void* pArg1, void* pArg2)
{
    sub_0000000140F7F550(pArg1, pArg2, abs(g_0000000141C37838[g_0000000141E75CBC].nValue) - 1, 1.0f);
}
