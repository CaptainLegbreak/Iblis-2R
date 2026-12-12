struct D2Category141352880Strc;

extern D2Category141352880Strc g_0000000141D38100;   // 0x0000000141D38100

struct D2Code141352880Strc
{
    int nCode;                          // 0x00
    D2Category141352880Strc* pCategory; // 0x08
};

// 0x0000000141352880
D2Code141352880Strc sub_0000000141352880()
{
    D2Code141352880Strc tCode;
    tCode.nCode = 1;
    tCode.pCategory = &g_0000000141D38100;
    return tCode;
}
