unsigned int sub_00000001400C5D90(const char* szText, unsigned int nHash);   // 0x00000001400C5D90
void sub_00000001407CFAC0(int nHash);                      // 0x00000001407CFAC0

static inline unsigned char ToLower_1407CFA70(unsigned char c)
{
    return (unsigned char)(c - 'A') <= 25 ? (unsigned char)(c + 0x20) : c;
}

// 0x00000001407CFA70
void sub_00000001407CFA70(const char* szText)
{
    unsigned char c = (unsigned char)*szText;
    unsigned int nHash = 0x811C9DC5;
    if (c)
    {
        unsigned char nLower = ToLower_1407CFA70(c);
        nHash = sub_00000001400C5D90(szText + 1, (nHash ^ nLower) * 0x1000193);
    }
    sub_00000001407CFAC0(nHash);
}
