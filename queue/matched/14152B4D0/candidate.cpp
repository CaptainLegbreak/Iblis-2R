extern const char g_000000014164FF38[];   // 0x000000014164FF38

typedef void (*sub_000000014152B4D0_Fn)();
struct sub_00000001405DBF60_Object;
extern sub_00000001405DBF60_Object g_0000000141C1BEB0;   // 0x0000000141C1BEB0

// A dynamic initializer (the compiler's ??__E symbol): a function-pointer global set to a function's address.
// 0x000000014152B4D0
void sub_000000014152B4D0()
{
    *reinterpret_cast<const void**>(&g_0000000141C1BEB0) = g_000000014164FF38;
}
