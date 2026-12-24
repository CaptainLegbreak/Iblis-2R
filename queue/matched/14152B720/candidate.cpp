// Stands for the compiler's dynamic initializer (??__E) of a global object whose constructor only sets its
// vtable (one shared vtable at 0x14164FF38).
extern const char g_000000014164FF38[];   // 0x000000014164FF38
extern const void* g_0000000141C1BEE0;   // 0x0000000141C1BEE0
// iblis: differs the other unit only takes its address; here its first 8 bytes (the vtable pointer) are written

// 0x000000014152B720
void sub_000000014152B720()
{
    g_0000000141C1BEE0 = (void* const*)g_000000014164FF38;
}
