extern const char g_000000014173CBA8[];   // 0x000000014173CBA8

typedef void (*sub_00000001415B6650_Fn)();
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// A dynamic initializer (the compiler's ??__E symbol): a function-pointer global set to a function's address.
// 0x00000001415B6650
void sub_00000001415B6650()
{
    *reinterpret_cast<const void**>((char*)&g_0000000141A87F18) = g_000000014173CBA8;
}
