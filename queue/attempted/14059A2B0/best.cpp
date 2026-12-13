// Returns this type's id, taken once from the shared id counter on first use (a thread-safe function-local static).
extern int g_0000000141F6C978;   // 0x0000000141F6C978

// 0x000000014059A2B0
int sub_000000014059A2B0()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}
