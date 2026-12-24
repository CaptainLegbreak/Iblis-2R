extern const char g_000000014164FF38[];   // 0x000000014164FF38

typedef void (*sub_000000014152C6E0_Fn)();
extern void** g_0000000141C1C3F0;   // 0x0000000141C1C3F0

// A dynamic initializer (the compiler's ??__E symbol): a function-pointer global set to a function's address.
// 0x000000014152C6E0
void sub_000000014152C6E0()
{
    *reinterpret_cast<const void**>((char*)&g_0000000141C1C3F0) = g_000000014164FF38;
}
