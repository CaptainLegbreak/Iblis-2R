struct Size_14095B9F0
{
    int nWidth;    // 0x00
    int nHeight;   // 0x04
};

struct Point_14095B9F0
{
    int nX;        // 0x00
    int nY;        // 0x04
    int nValid;    // 0x08
};

struct Layout_14095B9F0
{
    char pad_0000[0x8];   // 0x00
    int nX;               // 0x08
    int nY;               // 0x0c
};

// 0x000000014095B9F0
Point_14095B9F0* sub_000000014095B9F0(const Layout_14095B9F0* pLayout, Point_14095B9F0* pResult, const Size_14095B9F0* pScreen)
{
    Size_14095B9F0 tScreen = *pScreen;
    float fX = (float)pLayout->nX;
    float fY = (float)pLayout->nY;
    float fScale = (float)tScreen.nHeight / 2160.0f;
    fX *= fScale;
    fY *= fScale;
    int nX = (int)fX;
    int nY = (int)fY;
    pResult->nValid = 1;
    pResult->nY = nY;
    pResult->nX = nX;
    return pResult;
}
