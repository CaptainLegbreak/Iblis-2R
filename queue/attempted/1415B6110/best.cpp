void sub_000000014173CBA8();   // 0x000000014173CBA8

typedef void (*sub_00000001415B6110_Fn)();
extern sub_00000001415B6110_Fn g_0000000141A85EC0;   // 0x0000000141A85EC0
// iblis: differs used here through its own type; the other unit only handles the pointer

// A dynamic initializer (the compiler's ??__E symbol): a function-pointer global set to a function's address.
// 0x00000001415B6110
void sub_00000001415B6110()
{
    g_0000000141A85EC0 = sub_000000014173CBA8;
}
