struct UI
{
    char pad0[0xD0];
    void* group;   // 0xD0
};

struct Owner_140CB8C20
{
    char pad0[0x1B0];
    void* p1B0;   // 0x1B0
};

void sub_000000014015FA50(void* p);   // 0x000000014015FA50
void sub_000000014065CCD0(void* p, bool b);   // 0x000000014065CCD0
void sub_0000000140675990(Owner_140CB8C20* p);   // 0x0000000140675990
// iblis: differs the tail call passes the owner through in rcx
struct Panel_140CF9C10;
void sub_0000000140CF9C10(Panel_140CF9C10* pPanel);   // 0x0000000140CF9C10
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern unsigned char g_0000000141EDADCD;   // 0x0000000141EDADCD
extern int g_0000000141EDADD0;   // 0x0000000141EDADD0
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// 0x0000000140CB8C20
void sub_0000000140CB8C20(Owner_140CB8C20* pOwner)
{
    if (g_0000000141EBE4B7)
    {
        g_0000000141EDADCD = 1;
        sub_000000014015FA50((*(void**)&g_0000000141EDADD0));
        sub_000000014065CCD0(g_0000000141EF6910->group, true);
    }
    if (pOwner->p1B0)
        sub_0000000140CF9C10((Panel_140CF9C10*)pOwner->p1B0);
    sub_0000000140675990(pOwner);
}
