// 0x00000001400DD590
unsigned int sub_00000001400DD590(const char* szText, unsigned int nHash)
{
    return *szText
        ? sub_00000001400DD590(szText + 1, (nHash ^ (unsigned char)((unsigned char)(*szText - 'A') <= 25 ? *szText + 32 : *szText)) * 0x1000193)
        : nHash;
}
