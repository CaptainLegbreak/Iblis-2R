typedef int (*sub_0000000141539050_Function)(void* pContext);
typedef void (*sub_0000000141539050_Check)(void* pTarget);

extern sub_0000000141539050_Function g_0000000141D3AA80;   // 0x0000000141D3AA80
extern sub_0000000141539050_Check sub_00000001415DD258;   // 0x00000001415DD258

// 0x0000000141539050
int sub_0000000141539050(void* pContext)
{
    sub_0000000141539050_Function pfnTarget = g_0000000141D3AA80;
    if (pfnTarget == nullptr)
    {
        return static_cast<int>(0xBAD00007);
    }
    sub_00000001415DD258(reinterpret_cast<void*>(pfnTarget));
    return pfnTarget(pContext);
}
