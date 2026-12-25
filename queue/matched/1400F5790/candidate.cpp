// Finds the link whose unit id is dwUnitId in the global list, or null.
struct sub_0000000140C6D100_Link
{
    char _unk0x00[0x4];
    int nType;
    unsigned int dwUnitId;
    unsigned int dwOwnerId;
    char _unk0x10[0x10];
    char _unk0x24[0xC];
    sub_0000000140C6D100_Link* pNext;
};
extern sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0

// 0x00000001400F5790
sub_0000000140C6D100_Link* sub_00000001400F5790(unsigned int dwUnitId)
{
    for (sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0; pLink; pLink = pLink->pNext)
    {
        if (pLink->dwUnitId == dwUnitId)
            return pLink;
    }
    return nullptr;
}
