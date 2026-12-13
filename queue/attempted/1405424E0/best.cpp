// Returns this type's id, taken once from the global id counter on first use (a thread-safe static).
extern "C" unsigned long _tls_index;   // 0x00000001435B44C8
extern int g_0000000141F6C978;   // 0x0000000141F6C978

// 0x00000001405424E0
int sub_00000001405424E0()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}
