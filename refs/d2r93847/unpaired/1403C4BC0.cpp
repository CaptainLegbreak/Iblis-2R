// The first int of the 12-byte table entry (0x141D0BB40) for the index 0x1403C5820 returns.

struct sub_00000001403C4BC0_Entry
{
    int nValue;                                      // +0x00
    int nUnknown0x04;                                // +0x04
    int nUnknown0x08;                                // +0x08
};

int sub_00000001403C5820(void* pArg);   // 0x00000001403C5820
extern const sub_00000001403C4BC0_Entry g_0000000141D0BB40[];   // 0x0000000141D0BB40

// 0x00000001403C4BC0
int sub_00000001403C4BC0(void* pArg)
{
    return g_0000000141D0BB40[sub_00000001403C5820(pArg)].nValue;
}
