struct Settings_14057C330
{
    void* pOwner;         // 0x00
    int nIndex;           // 0x08
    float fRed;           // 0x0C
    float fGreen;         // 0x10
    float fBlue;          // 0x14
    float fAlpha;         // 0x18
    float fScale;         // 0x1C
    float fSize;          // 0x20
    long long nId;        // 0x24
    int nCount;           // 0x2C

    Settings_14057C330();
};

// 0x000000014057C330
Settings_14057C330::Settings_14057C330()
    : pOwner(0), nIndex(0), fRed(191.0f), fGreen(191.0f), fBlue(191.0f), fAlpha(191.0f),
      fScale(1.0f), fSize(4.0f), nId(-1), nCount(0)
{
}
