struct FormatInfo_140A36900
{
    unsigned int n00;                       // 0x00
    unsigned int n04;                       // 0x04
    unsigned int n08;                       // 0x08
    unsigned int nComponents;               // 0x0C
};
extern const FormatInfo_140A36900 g_0000000141671710[0x88];   // 0x0000000141671710
extern const unsigned int g_0000000141671F90[0x88];           // 0x0000000141671F90
inline FormatInfo_140A36900 GetInfo(unsigned char nFormat) { return g_0000000141671710[nFormat]; }

// Copies a colour's components in reverse order when the format asks for it; returns the copy, or the source as it is.
// 0x0000000140A36900
const unsigned int* sub_0000000140A36900(unsigned char nFormat, const unsigned int* pSource, unsigned int* pDest)
{
    if (nFormat < 0x88 && (g_0000000141671F90[nFormat] & 0x100))
    {
        const unsigned int nCount = GetInfo(nFormat).nComponents;
        for (unsigned int i = 0, n = nCount; n; )
            pDest[i++] = pSource[--n];
        return pDest;
    }
    return pSource;
}
