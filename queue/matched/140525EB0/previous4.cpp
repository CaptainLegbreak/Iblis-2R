extern char g_0000000141D0B978[]; // 0x141D0B978
struct Registry_140A15F10;
extern Registry_140A15F10 g_0000000141D0C9E8;   // 0x0000000141D0C9E8
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E15D60;   // 0x0000000141E15D60
// iblis: differs legacy source spelling; ABI-identical to the verified type
extern char g_0000000141E15DF8[]; // 0x141E15DF8
struct Owner_140901330
{
    void Add(void* pItem);   // 0x0000000140901330
};
void sub_0000000140A15F10(void*, int, void*); // 0x140A15F10
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140BC8180(void*, char*); // 0x140BC8180
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);

// 0x0000000140525EB0
void sub_0000000140525EB0(void** p)
{
    if (!p)
        return;
    ((Owner_140901330*)g_0000000141D0B978)->Add(p[0]);
    sub_0000000140A15F10(&g_0000000141D0C9E8, 25, p[1]);
    if (p[2])
        sub_0000000140A15F10(&g_0000000141D0C9E8, 20, p[2]);
    sub_0000000140A15F10(&g_0000000141D0C9E8, 11, p[3]);
    AcquireSRWLockExclusive(g_0000000141E15DF8);
    sub_0000000140BC8180(&g_0000000141E15D60, reinterpret_cast<char*>(p));
    ReleaseSRWLockExclusive(g_0000000141E15DF8);
}
