extern const char g_000000014173CBA8[];   // 0x000000014173CBA8
// iblis: differs used here only by address

typedef void (*sub_00000001415BAE80_Fn)();
extern void** g_0000000141D0B5C0;   // 0x0000000141D0B5C0
// iblis: differs this storage holds a code pointer, written as raw pointer storage here

// A dynamic initializer (the compiler's ??__E symbol): a function-pointer global set to a function's address.
// 0x00000001415BAE80
void sub_00000001415BAE80()
{
    *reinterpret_cast<const void**>((char*)&g_0000000141D0B5C0) = g_000000014173CBA8;
}
