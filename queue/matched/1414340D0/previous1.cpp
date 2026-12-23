typedef void* (*sub_00000001414340D0_Fn)(void* pContext, void* p);
extern sub_00000001414340D0_Fn g_0000000141F68440;   // 0x0000000141F68440
// iblis: differs legacy source spelling; ABI-identical to the verified type
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern const char g_00000001416EC0E8[];   // 0x00000001416EC0E8
void* sub_0000000141585E48(void* p);   // 0x0000000141585E48
// iblis: differs the tail call returns its result and passes the pointer in rcx

// 0x00000001414340D0
void* sub_00000001414340D0(void* p)
{
    if (p)
    {
        if (g_0000000141F68440)
            return g_0000000141F68440(g_0000000141F68450, p);
        return sub_0000000141585E48(p);
    }
    return (void*)g_00000001416EC0E8;
}
