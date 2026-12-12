extern char** g_0000000141D667D0;   // 0x0000000141D667D0
void free_environment(char** pEnv);

// 0x0000000141592B1C
void sub_0000000141592B1C(char*** ppEnv)
{
    if (*ppEnv != g_0000000141D667D0)
        free_environment(*ppEnv);
}
