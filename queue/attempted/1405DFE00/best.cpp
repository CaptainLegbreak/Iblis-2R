// Returns this type's id, taken once from the shared id counter on first use (a thread-safe function-local static).
extern int g_0000000141F6C978;   // 0x0000000141F6C978

// 0x00000001405DFE00
int sub_00000001405DFE00()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}
