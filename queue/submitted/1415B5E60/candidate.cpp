// Stands for the dynamic initializer of the global at 0x141D2C2D0: it points the global at the constant data at 0x14173BD40.
extern const char g_000000014173BD40;   // 0x000000014173BD40
extern const void* g_0000000141D2C2D0;   // 0x0000000141D2C2D0

// 0x00000001415B5E60
void sub_00000001415B5E60()
{
    g_0000000141D2C2D0 = &g_000000014173BD40;
}
