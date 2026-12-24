struct FormatInfo_1409C3C10
{
    unsigned int n00;                       // 0x00
    unsigned int n04;                       // 0x04
    unsigned int n08;                       // 0x08
    unsigned int nComponents;               // 0x0C
};
extern const FormatInfo_1409C3C10 g_000000014158F990[0x88];   // 0x000000014158F990
extern const unsigned int g_0000000141590210[0x88];           // 0x0000000141590210
inline FormatInfo_1409C3C10 GetInfo(unsigned char nFormat) { return g_000000014158F990[nFormat]; }

// Copies a colour's components in reverse order when the format asks for it; returns the copy, or the source as it is.
// 0x00000001409C3C10
const unsigned int* sub_00000001409C3C10(unsigned char nFormat, const unsigned int* pSource, unsigned int* pDest)
{
    if (nFormat < 0x88 && (g_0000000141590210[nFormat] & 0x100))
    {
        const unsigned int nCount = GetInfo(nFormat).nComponents;
        for (unsigned int i = 0, n = nCount; n; )
            pDest[i++] = pSource[--n];
        return pDest;
    }
    return pSource;
}
