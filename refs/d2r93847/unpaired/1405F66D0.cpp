typedef int (*sub_00000001405F66D0_Callback)();

extern sub_00000001405F66D0_Callback g_00000001432EF878;   // 0x00000001432EF878
extern int g_00000001423AE4C4;   // 0x00000001423AE4C4

// 0x00000001405F66D0
int sub_00000001405F66D0()
{
    int nValue = g_00000001423AE4C4;
    if (g_00000001432EF878)
    {
        nValue = g_00000001432EF878();
    }

    return nValue != -1 ? nValue : 0;
}
