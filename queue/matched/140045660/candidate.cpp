void sub_0000000140A7F280();   // 0x0000000140A7F280

typedef void (*sub_0000000140045660_Fn)();
extern sub_0000000140045660_Fn g_0000000141DEAF90;   // 0x0000000141DEAF90

// A dynamic initializer (the compiler's ??__E symbol): a function-pointer global set to a function's address.
// 0x0000000140045660
void sub_0000000140045660()
{
    g_0000000141DEAF90 = sub_0000000140A7F280;
}
