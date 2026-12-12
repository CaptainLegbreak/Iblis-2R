typedef void (*CallbackFn)();
extern CallbackFn g_0000000141D68238;   // 0x0000000141D68238

// 0x000000014005F3E0
int sub_000000014005F3E0()
{
    if (g_0000000141D68238)
        g_0000000141D68238();
    return 0;
}
