void sub_000000014173CBA8();   // 0x000000014173CBA8

typedef void (*sub_00000001415B9620_Fn)();
extern sub_00000001415B9620_Fn g_00000001420649C0;   // 0x00000001420649C0

// A dynamic initializer (the compiler's ??__E symbol): a function-pointer global set to a function's address.
// 0x00000001415B9620
void sub_00000001415B9620()
{
    g_00000001420649C0 = sub_000000014173CBA8;
}
