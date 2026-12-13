// Returns this type's id, taken once from the shared id counter on first use (thread-safe static).

extern int g_0000000141F6C978;   // 0x0000000141F6C978

// 0x000000014059A000
int sub_000000014059A000()
{
    static int s_nTypeId = g_0000000141F6C978++;
    return s_nTypeId;
}
