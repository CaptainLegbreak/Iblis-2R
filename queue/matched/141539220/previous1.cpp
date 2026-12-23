typedef int (*sub_0000000141539220_Function)(void* pContext);
typedef void (*sub_0000000141539220_Check)(void* pTarget);

extern sub_0000000141539220_Function g_0000000141D3AA98;   // 0x0000000141D3AA98
extern sub_0000000141539220_Check sub_00000001415DD258;   // 0x00000001415DD258

// 0x0000000141539220
int sub_0000000141539220(void* pContext)
{
    sub_0000000141539220_Function pfnTarget = g_0000000141D3AA98;
    if (pfnTarget == nullptr)
    {
        return static_cast<int>(0xBAD00007);
    }
    sub_00000001415DD258(reinterpret_cast<void*>(pfnTarget));
    return pfnTarget(pContext);
}
