#include "D2Assert.h"

struct Settings_077F30
{
    char pad0[0x18];
    float f18;
    char pad1C[0x40];
    unsigned char n5C;                      // 0x5C
};

extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
bool sub_00000001400A3BB0(void* pTable, unsigned long long nHash);   // 0x00000001400A3BB0
void sub_00000001400F8DE0(void*, unsigned long long, bool*); // 0x1400F8DE0

// 0x0000000140101810
void sub_0000000140101810(unsigned char* pEvent)
{
    D2_ASSERT(*pEvent == 0x97);
    if (!g_0000000141E11688 || g_0000000141E11688->n5C != 1) {
        bool bValue = sub_00000001400A3BB0(g_0000000141EF6918, 0xF2D7CF8E9CC08212ull) ^ 1;
        sub_00000001400F8DE0(g_0000000141EF6918, 0xF2D7CF8E9CC08212ull, &bValue);
    }
}
