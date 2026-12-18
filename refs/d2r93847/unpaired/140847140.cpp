// True unless the block the global 0x143440170 points to exists and its flag at +0xD8 is clear.

struct D2Global143440170Strc
{
    char _unk0x00[0xD8];
    bool bFlagD8;                                    // +0xD8
};

extern D2Global143440170Strc* g_0000000143440170;   // 0x0000000143440170

// 0x0000000140847140
bool sub_0000000140847140()
{
    return !g_0000000143440170 || g_0000000143440170->bFlagD8;
}
