struct UI
{
    char pad0[0xD0];
    void* group;   // 0xD0
};

struct Owner_140C3D9F0
{
    char pad0[0x1B0];
    void* p1B0;   // 0x1B0
};

void sub_0000000140133DD0(void* p);   // 0x0000000140133DD0
void sub_00000001405ED370(void* p, bool b);   // 0x00000001405ED370
void sub_00000001406060E0(Owner_140C3D9F0* p);   // 0x00000001406060E0
// iblis: differs the tail call passes the owner through in rcx
struct Panel_140C76E60;
void sub_0000000140C76E60(Panel_140C76E60* pPanel);   // 0x0000000140C76E60
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern unsigned char g_0000000141DEBB2D;   // 0x0000000141DEBB2D
extern int g_0000000141DEBB30;   // 0x0000000141DEBB30
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// 0x0000000140C3D9F0
void sub_0000000140C3D9F0(Owner_140C3D9F0* pOwner)
{
    if (g_0000000141DCF25F)
    {
        g_0000000141DEBB2D = 1;
        sub_0000000140133DD0((*(void**)&g_0000000141DEBB30));
        sub_00000001405ED370(g_0000000141E076A8->group, true);
    }
    if (pOwner->p1B0)
        sub_0000000140C76E60((Panel_140C76E60*)pOwner->p1B0);
    sub_00000001406060E0(pOwner);
}
