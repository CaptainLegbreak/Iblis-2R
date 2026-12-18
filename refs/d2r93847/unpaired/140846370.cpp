// The value 0x1409EE990 returns, or the override at 0x14246E754 when the flag at 0x1434401C7 is set.

float sub_00000001409EE990();   // 0x00000001409EE990
extern bool g_00000001434401C7;   // 0x00000001434401C7
extern float g_000000014246E754;   // 0x000000014246E754

// 0x0000000140846370
float sub_0000000140846370()
{
    float fValue = sub_00000001409EE990();
    if (g_00000001434401C7)
    {
        fValue = g_000000014246E754;
    }

    return fValue;
}
