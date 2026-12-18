// The flag at +0xB9 of the block the global 0x143440170 points to; without the block, 0x140650210 decides.

struct D2Global143440170Strc
{
    char _unk0x00[0xB9];
    bool bFlagB9;                                    // +0xB9
};

extern D2Global143440170Strc* g_0000000143440170;   // 0x0000000143440170
bool sub_0000000140650210();   // 0x0000000140650210

// 0x0000000140846210
bool sub_0000000140846210()
{
    if (g_0000000143440170)
    {
        return g_0000000143440170->bFlagB9;
    }
    return sub_0000000140650210();
}
