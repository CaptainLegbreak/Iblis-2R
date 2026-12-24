extern const void* const g_00000001416DF148[];   // 0x00000001416DF148
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

extern void* const* g_0000000142532330;   // 0x0000000142532330
extern char g_0000000142532338[];   // 0x0000000142532338

// Destroys the global object at 0x142532330 (its destructor inlined): derived vtable, member, base vtable.
// 0x000000014154A2E0
void sub_000000014154A2E0()
{
    g_0000000142532330 = (void* const*)((char*)g_00000001416DF148);
    sub_0000000140A02FE0(g_0000000142532338);
    g_0000000142532330 = (void* const*)g_000000014167F0C8;
}
