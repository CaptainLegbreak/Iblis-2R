extern char g_0000000141C1C7A8[]; // 0x141C1C7A8
struct Registry_1409A3300;
extern Registry_1409A3300 g_0000000141C1D818;   // 0x0000000141C1D818
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D26AE0;   // 0x0000000141D26AE0
extern char g_0000000141D26B78[]; // 0x141D26B78
struct Owner_14088FD90
{
    void Add(void* pItem);   // 0x000000014088FD90
};
void sub_00000001409A3300(void*, int, void*); // 0x1409A3300
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140B4DDE0(void*, char*); // 0x140B4DDE0
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);

// 0x00000001404B75E0
void sub_00000001404B75E0(void** p)
{
    if (!p)
        return;
    ((Owner_14088FD90*)g_0000000141C1C7A8)->Add(p[0]);
    sub_00000001409A3300(&g_0000000141C1D818, 25, p[1]);
    if (p[2])
        sub_00000001409A3300(&g_0000000141C1D818, 20, p[2]);
    sub_00000001409A3300(&g_0000000141C1D818, 11, p[3]);
    AcquireSRWLockExclusive(g_0000000141D26B78);
    sub_0000000140B4DDE0(&g_0000000141D26AE0, reinterpret_cast<char*>(p));
    ReleaseSRWLockExclusive(g_0000000141D26B78);
}
