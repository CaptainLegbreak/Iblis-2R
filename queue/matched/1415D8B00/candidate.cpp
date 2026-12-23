extern char g_00000001417CC7D0[];   // 0x00000001417CC7D0
// iblis: differs legacy source spelling; ABI-identical to the verified type
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
// iblis: differs legacy source spelling; ABI-identical to the verified type

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

extern void* const* g_0000000142621E90;   // 0x0000000142621E90
extern char g_0000000142621E98[];   // 0x0000000142621E98

// Destroys the global object at 0x142621E90 (its destructor inlined): derived vtable, member, base vtable.
// 0x00000001415D8B00
void sub_00000001415D8B00()
{
    g_0000000142621E90 = (void* const*)g_00000001417CC7D0;
    sub_0000000140A7CCF0(g_0000000142621E98);
    g_0000000142621E90 = (void* const*)g_000000014176C5F0;
}
