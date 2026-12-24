struct Pair_140122F50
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
    Pair_140122F50 t14;               // 0x14
};

// 0x0000000140122F50
Rec14014E270::Rec14014E270()
    : nId(-1), t14()
{
    bEnabled = true;
    nCount = 4;
    nMax = 0xff;
}
