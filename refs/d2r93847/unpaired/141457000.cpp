// The count 0x1429E32D0 read under the lock 0x1429E32B8, times 0xC0. Written from the disassembly.

struct D2PoolLock;

extern D2PoolLock g_00000001429E32B8;   // 0x00000001429E32B8
extern unsigned long long g_00000001429E32D0;   // 0x00000001429E32D0
void sub_000000014122AD60(D2PoolLock* pLock);   // 0x000000014122AD60
void sub_000000014122AD90(D2PoolLock* pLock);   // 0x000000014122AD90

// 0x0000000141457000
int sub_0000000141457000()
{
    sub_000000014122AD60(&g_00000001429E32B8);
    const unsigned long long nCount = g_00000001429E32D0;
    sub_000000014122AD90(&g_00000001429E32B8);
    return static_cast<int>(nCount * 0xC0);
}
