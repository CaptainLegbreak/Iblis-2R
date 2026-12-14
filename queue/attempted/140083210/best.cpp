// 0x0000000140083210: packs a small settings snapshot: a count (from the settings in modes 1 and 2, else 1), the
// helper's flag, the settings byte at 0x5C and a code for the current mode.

bool sub_0000000140082F30();   // 0x0000000140082F30
extern int g_0000000141D68240;   // 0x0000000141D68240

struct Settings_077F30
{
    char pad0[0x5C];
    unsigned char n5C;                      // 0x5C
    char pad5D[3];
    int n60;                                // 0x60
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688

struct Snapshot_140083210
{
    int nCount;                             // 0x00
    bool bFlag;                             // 0x04
    unsigned char n5C;                      // 0x05
    unsigned char nCode;                    // 0x06
};

inline unsigned char ModeCode_140083210(int nMode)
{
    switch (nMode)
    {
    case 0:
        return 3;
    case 5:
    case 6:
        return 1;
    case 7:
    case 8:
        return 2;
    }
    return 0;
}

// 0x0000000140083210
Snapshot_140083210 sub_0000000140083210()
{
    Snapshot_140083210 tResult;
    tResult.bFlag = sub_0000000140082F30();
    tResult.nCode = ModeCode_140083210(g_0000000141D68240);
    tResult.n5C = g_0000000141E11688->n5C;
    switch (g_0000000141D68240)
    {
    case 1:
    case 2:
        tResult.nCount = g_0000000141E11688->n60;
        break;
    default:
        tResult.nCount = 1;
        break;
    }
    return tResult;
}
