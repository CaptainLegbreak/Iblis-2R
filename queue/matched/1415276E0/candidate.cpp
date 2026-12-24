void sub_000000014164F200();   // 0x000000014164F200

typedef void (*sub_00000001415276E0_Fn)();
extern sub_00000001415276E0_Fn g_0000000141C3D0B0;   // 0x0000000141C3D0B0

// A dynamic initializer (the compiler's ??__E symbol): a function-pointer global set to a function's address.
// 0x00000001415276E0
void sub_00000001415276E0()
{
    g_0000000141C3D0B0 = sub_000000014164F200;
}
