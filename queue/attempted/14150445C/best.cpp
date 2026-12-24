extern char** g_0000000141C775D0;   // 0x0000000141C775D0
void free_environment(char** pEnv);

// 0x000000014150445C
void sub_000000014150445C(char*** ppEnv)
{
    if (*ppEnv != g_0000000141C775D0)
        free_environment(*ppEnv);
}
