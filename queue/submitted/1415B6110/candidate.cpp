// Stands for the dynamic initializer of the global at 0x141A85EC0: it points the global at the constant data at 0x14173CBA8.
extern const char g_000000014173CBA8;   // 0x000000014173CBA8
extern const void* g_0000000141A85EC0;   // 0x0000000141A85EC0

// 0x00000001415B6110
void sub_00000001415B6110()
{
    g_0000000141A85EC0 = &g_000000014173CBA8;
}
