// Replaces every occurrence of one character in a string by another and returns the string.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

String_1400357E0* sub_0000000140AAA150(String_1400357E0* pString, unsigned long long nPos, unsigned long long nLength, unsigned long long nCount, char ch);   // 0x0000000140AAA150

inline bool IsEqual(char chA, char chB)
{
    return chA == chB;
}

inline unsigned long long Find(const char* pText, unsigned long long nSize, const char* pWanted, unsigned long long nStart, unsigned long long nLength)
{
    if (nStart > nSize)
        return ~0ull;
    if (!nLength)
        return nStart;
    for (unsigned long long nPos = nStart; nPos + nLength <= nSize; ++nPos)
    {
        for (unsigned long long i = 0; i < nLength; ++i)
        {
            if (!IsEqual(pText[nPos + i], pWanted[i]))
                goto Next;
        }
        return nPos;
    Next:;
    }
    return ~0ull;
}

inline unsigned long long Find(const String_1400357E0* pString, char ch, unsigned long long nStart)
{
    return Find(pString->pData, pString->nSize, &ch, nStart, 1);
}

// 0x0000000140AAA070
String_1400357E0* sub_0000000140AAA070(String_1400357E0* pString, char chOld, char chNew)
{
    for (unsigned long long nPos = Find(pString, chOld, 0); nPos <= pString->nSize; nPos = Find(pString, chOld, nPos + 1))
        sub_0000000140AAA150(pString, nPos, 1, 1, chNew);
    return pString;
}
