inline char ToLower_140BC5FB0(char c)
{
    return (unsigned int)(c - 'A') <= 25 ? c + 32 : c;
}

// Compares two strings, ignoring the case of ASCII letters; returns the difference of the first lowercased
// characters that differ.
// 0x0000000140BC5FB0
int sub_0000000140BC5FB0(const char* szFirst, const char* szSecond)
{
    int nFirst;
    int nSecond;
    do
    {
        nFirst = (unsigned char)ToLower_140BC5FB0(*szFirst++);
        nSecond = (unsigned char)ToLower_140BC5FB0(*szSecond++);
    } while (nFirst && nFirst == nSecond);
    return nFirst - nSecond;
}
