unsigned int sub_00000001400DD590(const char* szText, unsigned int nHash);   // 0x00000001400DD590
void sub_0000000140840C20(int nHash);                      // 0x0000000140840C20

static inline unsigned char ToLower_140840BD0(unsigned char c)
{
    return (unsigned char)(c - 'A') <= 25 ? (unsigned char)(c + 0x20) : c;
}

// 0x0000000140840BD0
void sub_0000000140840BD0(const char* szText)
{
    unsigned char c = (unsigned char)*szText;
    unsigned int nHash = 0x811C9DC5;
    if (c)
    {
        unsigned char nLower = ToLower_140840BD0(c);
        nHash = sub_00000001400DD590(szText + 1, (nHash ^ nLower) * 0x1000193);
    }
    sub_0000000140840C20(nHash);
}
