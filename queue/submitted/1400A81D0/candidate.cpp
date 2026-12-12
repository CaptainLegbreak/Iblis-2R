// Stores whether the referenced mode is 0 and whether it is 2 in two global flags.
extern int g_0000000141A88E08;   // 0x0000000141A88E08
extern int g_00000001419E6618;   // 0x00000001419E6618

// 0x00000001400A81D0
void sub_00000001400A81D0(void* pUnused, const int* pnMode)
{
    int nMode = *pnMode;
    g_0000000141A88E08 = nMode == 0;
    g_00000001419E6618 = nMode == 2;
}
