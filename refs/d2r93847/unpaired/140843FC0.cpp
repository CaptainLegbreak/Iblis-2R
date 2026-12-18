// Sets the flag at +0xB8 of the block the global 0x143440170 points to, when there is one.

struct D2Global143440170Strc
{
    char _unk0x00[0xB8];
    bool bFlagB8;                                    // +0xB8
};

extern D2Global143440170Strc* g_0000000143440170;   // 0x0000000143440170

// 0x0000000140843FC0
void sub_0000000140843FC0()
{
    if (g_0000000143440170)
    {
        g_0000000143440170->bFlagB8 = true;
    }
}
