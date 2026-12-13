// Returns this type's id, taken once from the shared id counter on first use (thread-safe static).

extern int g_0000000141F6C978;   // 0x0000000141F6C978

// 0x0000000140599F70
int sub_0000000140599F70()
{
    static int s_nTypeId = g_0000000141F6C978++;
    return s_nTypeId;
}
