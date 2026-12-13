void sub_000000014173BD40();   // 0x000000014173BD40

typedef void (*sub_00000001415B5E60_Fn)();
extern sub_00000001415B5E60_Fn g_0000000141D2C2D0;   // 0x0000000141D2C2D0

// A dynamic initializer (the compiler's ??__E symbol): a function-pointer global set to a function's address.
// 0x00000001415B5E60
void sub_00000001415B5E60()
{
    g_0000000141D2C2D0 = sub_000000014173BD40;
}
