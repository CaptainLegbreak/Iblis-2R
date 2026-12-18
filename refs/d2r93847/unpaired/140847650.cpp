// Sets the flag at +0xDA of the block the global 0x143440170 points to, when there is one.

struct D2Global143440170Strc
{
    char _unk0x00[0xDA];
    bool bFlagDA;                                    // +0xDA
};

extern D2Global143440170Strc* g_0000000143440170;   // 0x0000000143440170

// 0x0000000140847650
void sub_0000000140847650()
{
    if (g_0000000143440170)
    {
        g_0000000143440170->bFlagDA = true;
    }
}
