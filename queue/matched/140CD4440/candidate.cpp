struct sub_0000000140CD3FC0_Hooks
{
    char pad0[0xE0];
    void (* volatile pfnE0)(void* p1, void* p2, void* p3, void* p4);   // non-original: volatile keeps the original's early load of the pointer into a register
};
extern sub_0000000140CD3FC0_Hooks* g_0000000141E759B8;   // 0x0000000141E759B8

// 0x0000000140CD4440
void sub_0000000140CD4440(void* p1, void* p2, void* p3, void* p4)
{
    g_0000000141E759B8->pfnE0(p1, p2, p3, p4);
}
