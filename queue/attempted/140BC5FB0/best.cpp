inline unsigned char ToLower_140BC5FB0(unsigned char c)
{
    return (unsigned int)((signed char)c + -65) <= 25u ? (unsigned char)(c + 32) : c;
}

// Compares two strings, ignoring the case of ASCII letters; returns the difference of the first lowercased
// characters that differ.
// 0x0000000140BC5FB0
int sub_0000000140BC5FB0(const char* szFirst, const char* szSecond)
{
    const unsigned char* pFirst = (const unsigned char*)szFirst;
    const unsigned char* pSecond = (const unsigned char*)szSecond;
    int nFirst;
    int nSecond;
    do
    {
        nFirst = ToLower_140BC5FB0(*pFirst++);
        nSecond = ToLower_140BC5FB0(*pSecond++);
    } while (nFirst && nFirst == nSecond);
    return nFirst - nSecond;
}
