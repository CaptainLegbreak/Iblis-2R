struct sub_0000000140D58220_Hooks
{
    char pad0[0xD8];
    void (* volatile pfnD8)(void* p1, void* p2, void* p3);   // non-original: volatile keeps the original's early load of the pointer into a register
};
extern sub_0000000140D58220_Hooks* g_0000000141F64C28;   // 0x0000000141F64C28

// 0x0000000140D58680
void sub_0000000140D58680(void* p1, void* p2, void* p3)
{
    g_0000000141F64C28->pfnD8(p1, p2, p3);
}
