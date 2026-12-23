extern const char g_000000014173CBA8[];   // 0x000000014173CBA8
// iblis: differs used here only by address

typedef void (*sub_00000001415B9C70_Fn)();
struct sub_000000014064B710_Object;
extern sub_000000014064B710_Object g_0000000141D0B0D0;   // 0x0000000141D0B0D0
// iblis: differs this storage holds a code pointer, written as raw pointer storage here

// A dynamic initializer (the compiler's ??__E symbol): a function-pointer global set to a function's address.
// 0x00000001415B9C70
void sub_00000001415B9C70()
{
    *reinterpret_cast<const void**>(&g_0000000141D0B0D0) = g_000000014173CBA8;
}
