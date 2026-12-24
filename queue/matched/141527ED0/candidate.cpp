extern const char g_000000014164FF38[];   // 0x000000014164FF38

typedef void (*sub_0000000141527ED0_Fn)();
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// A dynamic initializer (the compiler's ??__E symbol): a function-pointer global set to a function's address.
// 0x0000000141527ED0
void sub_0000000141527ED0()
{
    *reinterpret_cast<const void**>((char*)&g_0000000141998D18) = g_000000014164FF38;
}
