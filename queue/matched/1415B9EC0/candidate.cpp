// Stands for the compiler's dynamic initializer (??__E) of a global object whose constructor only sets its
// vtable (one shared vtable at 0x14173CBA8).
extern const char g_000000014173CBA8[];   // 0x000000014173CBA8
extern const void* g_0000000141D0B100;   // 0x0000000141D0B100
// iblis: differs the other unit only takes its address; here its first 8 bytes (the vtable pointer) are written

// 0x00000001415B9EC0
void sub_00000001415B9EC0()
{
    g_0000000141D0B100 = (void* const*)g_000000014173CBA8;
}
