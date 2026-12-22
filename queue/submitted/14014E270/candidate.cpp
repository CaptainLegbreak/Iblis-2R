struct Pair_14014E270
{
    int n0;
    int n4;
};

struct Rec14014E270
{
    Rec14014E270();

    long long nId;               // 0x00
    bool bEnabled;               // 0x08
    int nCount;                  // 0x0C
    int nMax;                    // 0x10
    Pair_14014E270 t14;               // 0x14
};

// 0x000000014014E270
Rec14014E270::Rec14014E270()
    : nId(-1), t14()
{
    bEnabled = true;
    nCount = 4;
    nMax = 0xff;
}
