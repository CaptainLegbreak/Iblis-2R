extern const char g_000000014164FF38[];   // 0x000000014164FF38

typedef void (*sub_0000000141527990_Fn)();
extern char g_0000000141996CC0[];   // 0x0000000141996CC0

// A dynamic initializer (the compiler's ??__E symbol): a function-pointer global set to a function's address.
// 0x0000000141527990
void sub_0000000141527990()
{
    *reinterpret_cast<const void**>(g_0000000141996CC0) = g_000000014164FF38;
}
