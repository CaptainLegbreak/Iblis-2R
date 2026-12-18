// Sets the mode flag 0x1435621AC: when it changes, hands the window 0x141209EA0 returns either 0x1435621B0 (on) or
// null (off) to 0x14130CB7B, then stores the flag.

extern bool g_00000001435621AC;   // 0x00000001435621AC
extern void* g_00000001435621B0;   // 0x00000001435621B0
void* sub_0000000141209EA0();   // 0x0000000141209EA0
void sub_000000014130CB7B(void* pWindow, void* pValue);   // 0x000000014130CB7B

// 0x0000000141216D80
void sub_0000000141216D80(bool bEnable)
{
    if (bEnable != g_00000001435621AC)
    {
        void* pWindow = sub_0000000141209EA0();
        sub_000000014130CB7B(pWindow, bEnable ? g_00000001435621B0 : nullptr);
        g_00000001435621AC = bEnable;
    }
}
