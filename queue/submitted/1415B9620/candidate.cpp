// Stands for the compiler's dynamic initializer (??__E) of a global object whose constructor only sets its
// vtable (one shared vtable at 0x14173CBA8).
extern void* const g_000000014173CBA8[];   // 0x000000014173CBA8
extern const void* g_00000001420649C0;   // 0x00000001420649C0

// 0x00000001415B9620
void sub_00000001415B9620()
{
    g_00000001420649C0 = g_000000014173CBA8;
}
