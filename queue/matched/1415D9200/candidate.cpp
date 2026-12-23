extern const void* g_0000000142621EE0;   // 0x0000000142621EE0
extern char g_0000000142621EE8[];   // 0x0000000142621EE8
extern char g_00000001417CC7D0[];   // 0x00000001417CC7D0
// iblis: differs legacy source spelling; ABI-identical to the verified type
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
// iblis: differs legacy source spelling; ABI-identical to the verified type
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// 0x00000001415D9200
// Stands for the compiler's atexit destructor of the global object at 0x142621EE0: the derived destructor (vtable,
// member at +8), then the base's vtable.
void sub_00000001415D9200()
{
    g_0000000142621EE0 = (const void* const*)g_00000001417CC7D0;
    sub_0000000140A7CCF0(g_0000000142621EE8);
    g_0000000142621EE0 = (const void* const*)g_000000014176C5F0;
}
