struct D2Category1412C71E0Strc;

extern D2Category1412C71E0Strc g_0000000141C48F10;   // 0x0000000141C48F10

struct D2Code141352880Strc
{
    int nCode;                          // 0x00
    D2Category1412C71E0Strc* pCategory; // 0x08
};

// 0x00000001412C71E0
D2Code141352880Strc sub_00000001412C71E0()
{
    D2Code141352880Strc tCode;
    tCode.nCode = 1;
    tCode.pCategory = &g_0000000141C48F10;
    return tCode;
}
