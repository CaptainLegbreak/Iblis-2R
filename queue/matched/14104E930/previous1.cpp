// Per-format flags (bit 0: block compressed) and bytes per pixel for uncompressed formats.
extern const unsigned char g_00000001416D1D30[]; // 0x00000001416D1D30
extern const unsigned char g_00000001416D1D58[]; // 0x00000001416D1D58

struct Extent_14104E930
{
    unsigned int nWidth;
    unsigned int nHeight;
    unsigned int nDepth;
};

inline unsigned int Max_14104E930(const unsigned int& a, unsigned int b)
{
    return a > b ? a : b;
}

// The byte size of an image of the given format and extent: 4x4 blocks of 8 or 16 bytes for the block formats,
// with minimum sizes for the last two groups, else bytes per pixel times the pixel count.
// 0x000000014104E930
unsigned int sub_000000014104E930(int nFormat, const Extent_14104E930* pExtent)
{
    if (g_00000001416D1D30[nFormat] & 1)
    {
        unsigned int nWidth = pExtent->nWidth;
        unsigned int nHeight = pExtent->nHeight;
        unsigned int nDepth = pExtent->nDepth;
        unsigned int nBlocks = ((nHeight + 3) >> 2) * ((nWidth + 3) >> 2) * nDepth;
        switch (nFormat)
        {
        case 8:
        case 9:
        case 16:
        case 17:
        case 19:
            return nBlocks * 8;
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 18:
            return nBlocks * 16;
        case 20:
        case 21:
        case 24:
        case 25:
        {
            unsigned int nW = Max_14104E930(nWidth, 8);
            unsigned int nH = Max_14104E930(nHeight, 8);
            return ((nW + 3) >> 2) * ((nH + 3) >> 2) * nDepth * 8;
        }
        case 22:
        case 23:
        case 26:
        case 27:
        {
            unsigned int nW = Max_14104E930(nWidth, 16);
            unsigned int nH = Max_14104E930(nHeight, 8);
            return ((nW + 7) & ~7u) * ((nH + 3) >> 2) * nDepth;
        }
        }
        return 0;
    }
    return g_00000001416D1D58[nFormat] * pExtent->nDepth * pExtent->nHeight * pExtent->nWidth;
}
