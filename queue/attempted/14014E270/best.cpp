struct Rec14014E270
{
    Rec14014E270();
    long long nId;               // +0x00
    bool bEnabled;               // +0x08
    int nCount;                  // +0x0C
    int nMax;                    // +0x10
    int nUnk14;                  // +0x14
    int nUnk18;                  // +0x18
};

// 0x000000014014E270
Rec14014E270::Rec14014E270()
    : nId(-1), bEnabled(true), nCount(4), nMax(0xff), nUnk14(), nUnk18()
{
}
