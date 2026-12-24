typedef int (*sub_00000001414AAA10_Function)(void* pContext);
typedef void (*GuardCheck_000000014154F220)(void* pTarget);

extern sub_00000001414AAA10_Function g_0000000141C4B880;   // 0x0000000141C4B880
extern GuardCheck_000000014154F220 g_000000014154F220;   // 0x000000014154F220

// 0x00000001414AAA10
int sub_00000001414AAA10(void* pContext)
{
    sub_00000001414AAA10_Function pfnTarget = g_0000000141C4B880;
    if (pfnTarget == nullptr)
    {
        return static_cast<int>(0xBAD00007);
    }
    g_000000014154F220(reinterpret_cast<void*>(pfnTarget));
    return pfnTarget(pContext);
}
