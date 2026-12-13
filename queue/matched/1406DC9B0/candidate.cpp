unsigned int sub_00000001400DD590(const char* szText, unsigned int nHash);   // 0x00000001400DD590

struct sub_00000001406DC9B0_Hash
{
    unsigned int nValue;
};

static inline unsigned int HashText(const char* szText, unsigned int nHash)
{
    unsigned char c = (unsigned char)szText[0];
    if (c)
    {
        unsigned char lower = (unsigned char)(c - 'A') <= 25 ? (unsigned char)(c + 0x20) : c;
        return sub_00000001400DD590(szText + 1, (lower ^ nHash) * 0x1000193);
    }
    return nHash;
}

// Case-insensitive FNV-1a hash of the text, first character folded here and the rest by the helper.
// 0x00000001406DC9B0
sub_00000001406DC9B0_Hash* sub_00000001406DC9B0(sub_00000001406DC9B0_Hash* pThis, const char* szText)
{
    pThis->nValue = 0x811C9DC5;
    pThis->nValue = HashText(szText, 0x811C9DC5);
    return pThis;
}
