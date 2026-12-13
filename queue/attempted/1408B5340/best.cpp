// Returns this type's id, taken once from the shared id counter on first use (a thread-safe function-local static).
extern int g_0000000141F6C978;   // 0x0000000141F6C978

// 0x00000001408B5340
int sub_00000001408B5340()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}
