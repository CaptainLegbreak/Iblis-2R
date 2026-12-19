void sub_000000014173CBA8();   // 0x000000014173CBA8

typedef void (*sub_00000001415B6650_Fn)();
extern sub_00000001415B6650_Fn g_0000000141A87F18;   // 0x0000000141A87F18
// iblis: differs used here through its own type; the other unit only handles the pointer

// A dynamic initializer (the compiler's ??__E symbol): a function-pointer global set to a function's address.
// 0x00000001415B6650
void sub_00000001415B6650()
{
    g_0000000141A87F18 = sub_000000014173CBA8;
}
