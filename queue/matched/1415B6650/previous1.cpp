extern const char g_000000014173CBA8[];   // 0x000000014173CBA8
// iblis: differs used here only by address

typedef void (*sub_00000001415B6650_Fn)();
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
// iblis: differs this storage holds a code pointer, written as raw pointer storage here

// A dynamic initializer (the compiler's ??__E symbol): a function-pointer global set to a function's address.
// 0x00000001415B6650
void sub_00000001415B6650()
{
    *reinterpret_cast<const void**>(g_0000000141A87F18) = g_000000014173CBA8;
}
