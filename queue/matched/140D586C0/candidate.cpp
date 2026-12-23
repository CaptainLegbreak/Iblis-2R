struct sub_0000000140D58220_Hooks
{
    void* apEntries[29];
    void (*pfnEntry29)();
};

extern sub_0000000140D58220_Hooks* g_0000000141F64C28;   // 0x0000000141F64C28

// 0x0000000140D586C0
void sub_0000000140D586C0()
{
    g_0000000141F64C28->pfnEntry29();
}
