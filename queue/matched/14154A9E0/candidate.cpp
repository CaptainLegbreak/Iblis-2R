extern const void* g_0000000142532380;   // 0x0000000142532380
extern char g_0000000142532388[];   // 0x0000000142532388
extern const void* const g_00000001416DF148[];   // 0x00000001416DF148
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// 0x000000014154A9E0
// Stands for the compiler's atexit destructor of the global object at 0x142532380: the derived destructor (vtable,
// member at +8), then the base's vtable.
void sub_000000014154A9E0()
{
    g_0000000142532380 = g_00000001416DF148;
    sub_0000000140A02FE0(g_0000000142532388);
    g_0000000142532380 = (const void* const*)g_000000014167F0C8;
}
