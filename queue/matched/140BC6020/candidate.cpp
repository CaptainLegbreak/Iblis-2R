// iblis: std:c++17
__forceinline char ToLower(int c)
{
    return c >= 'A' && c - 'A' <= 'Z' - 'A' ? static_cast<char>(c + 32) : static_cast<char>(c);
}

// Compares at most nLength characters of two strings without regard to the case of A to Z; returns the difference of
// the first characters that differ.
// 0x0000000140BC6020
int sub_0000000140BC6020(const char* szFirst, const char* szSecond, unsigned long long nLength)
{
    while (nLength--)
    {
        const char cFirst = *szFirst++;
        const int nFirst = static_cast<unsigned char>(ToLower(cFirst));
        const char cSecond = *szSecond++;
        const int nSecond = static_cast<unsigned char>(ToLower(cSecond));
        if (!nFirst || nFirst != nSecond)
            return nFirst - nSecond;
    }
    return 0;
}
