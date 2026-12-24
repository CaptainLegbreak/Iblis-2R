extern const unsigned short g_0000000141CF8320[256];   // 0x0000000141CF8320
int sub_00000001414E8050(const char* szString1, const char* szString2, unsigned long long nCount);   // 0x00000001414E8050

// Reads a "Generator = XXXX;" header line: packs up to four characters of the generator's name into *pGenerator and
// returns the offset just past the line's end (after a CR LF or LF CR pair, or a single end-of-line character), or 0
// when the text does not start with such a line.
// 0x00000001407A1B40
int sub_00000001407A1B40(const char* pText, int* pGenerator)
{
    if (!pText)
        return 0;
    char szKey[] = "Generator = ";
    if (sub_00000001414E8050(pText, szKey, 12))
        return 0;
    const char* pStart = pText + 12;
    const char* p = pStart;
    while (g_0000000141CF8320[(unsigned char)*p] & 0x880)
        ++p;
    if (*p != ';' || pStart == p)
        return 0;

    int nValue = 0;
    long long nLength = p - pStart;
    unsigned int nCount;
    if (nLength < 4)
        nCount = (unsigned int)nLength;
    else
        nCount = 4;
    for (unsigned int i = 0; i < nCount; ++i)
        nValue |= pStart[i] << (i * 8);
    *pGenerator = nValue;

    unsigned int nPos = (unsigned int)(p - pText) + 1;
    if (g_0000000141CF8320[(unsigned char)pText[nPos]] & 0x1000)
    {
        unsigned short nPair = *(const unsigned short*)&pText[nPos];
        if (nPair == 0x0a0d || nPair == 0x0d0a)
            ++nPos;
        ++nPos;
    }
    return nPos;
}
