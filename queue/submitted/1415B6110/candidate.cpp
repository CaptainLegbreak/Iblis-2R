extern const char g_000000014173CBA8[];   // 0x000000014173CBA8
// iblis: differs used here only by address

typedef void (*sub_00000001415B6110_Fn)();
extern char g_0000000141A85EC0[];   // 0x0000000141A85EC0
// iblis: differs this storage holds a code pointer, written as raw pointer storage here

// A dynamic initializer (the compiler's ??__E symbol): a function-pointer global set to a function's address.
// 0x00000001415B6110
void sub_00000001415B6110()
{
    *reinterpret_cast<const void**>(g_0000000141A85EC0) = g_000000014173CBA8;
}
