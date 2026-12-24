void sub_000000014164FF38();   // 0x000000014164FF38

typedef void (*sub_000000014152AEB0_Fn)();
extern sub_000000014152AEB0_Fn g_0000000141F753F0;   // 0x0000000141F753F0

// A dynamic initializer (the compiler's ??__E symbol): a function-pointer global set to a function's address.
// 0x000000014152AEB0
void sub_000000014152AEB0()
{
    g_0000000141F753F0 = sub_000000014164FF38;
}
