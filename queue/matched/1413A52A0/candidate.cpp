typedef void* (*sub_0000000140A74130_AllocFn)(void* pContext, void* p);
extern sub_0000000140A74130_AllocFn g_0000000141E791D0;   // 0x0000000141E791D0
// iblis: differs legacy source spelling; ABI-identical to the verified type
extern void* g_0000000141E791E0;   // 0x0000000141E791E0
void* sub_00000001414F7728(void* p);   // 0x00000001414F7728
// iblis: differs the tail call returns its result and passes the pointer in rcx

// 0x00000001413A52A0
void* sub_00000001413A52A0(void* p)
{
    if (p)
    {
        if (g_0000000141E791D0)
            return g_0000000141E791D0(g_0000000141E791E0, p);
        return sub_00000001414F7728(p);
    }
    return (void*)"";
}
