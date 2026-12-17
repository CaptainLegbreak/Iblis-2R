// D2R-only: an exit-time cleanup of two globals: the first only when set. Written from the disassembly.

extern void* g_0000000142887530;   // 0x0000000142887530
extern char g_0000000142887428[0x108];   // 0x0000000142887428

void sub_0000000141219C00(void** ppObject);   // 0x0000000141219C00
void sub_00000001412183E0(void* pObject);   // 0x00000001412183E0

// 0x0000000141C91330
void sub_0000000141C91330()
{
    if (g_0000000142887530)
    {
        sub_0000000141219C00(&g_0000000142887530);
    }
    sub_00000001412183E0(g_0000000142887428);
}
