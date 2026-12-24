struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};
String_140035890* sub_0000000140095AF0(String_140035890* pString, unsigned long long nCount, char chFill);   // 0x0000000140095AF0
void sub_00000001413AF9E0(char* pBuffer, unsigned long long nSize);   // 0x00000001413AF9E0

static const unsigned long long npos_1413AFC60 = (unsigned long long)-1;

__forceinline unsigned long long Find_1413AFC60(const String_140035890* pString, const char* pNeedle, unsigned long long nPos, unsigned long long nNeedle)
{
    const unsigned long long nSize = pString->nSize;
    if (nPos > nSize)
        return npos_1413AFC60;
    while (nPos + nNeedle <= nSize)
    {
        for (unsigned long long j = 0; ; ++j)
        {
            if (j >= nNeedle)
                return nPos;
            const char* p = pString->pData + nPos;
            for (int nNone = 0; nNone < 0; ++nNone) {}   // does nothing: keeps the start added before the index
            if (p[j] != pNeedle[j])
                break;
        }
        ++nPos;
    }
    return npos_1413AFC60;
}

// The first position from nPos of the character ch.
__forceinline unsigned long long Find_1413AFC60(const String_140035890* pString, char ch, unsigned long long nPos)
{
    return Find_1413AFC60(pString, &ch, nPos, 1);
}

__forceinline void Resize_1413AFC60(String_140035890* pString, unsigned long long nNewSize)
{
    unsigned long long nSize = pString->nSize;
    if (nNewSize == nSize)
        return;
    if (nNewSize < nSize)
    {
        pString->pData[nNewSize] = 0;
        pString->nSize = nNewSize;
    }
    else
        sub_0000000140095AF0(pString, nNewSize - nSize, 0);
}

// Fills the string through 0x1413AF9E0 in a buffer of at least 45 characters, then cuts it just after its first
// zero character.
// 0x00000001413AFC60
void sub_00000001413AFC60(String_140035890* pString)
{
    if (pString->nSize < 0x2D)
        sub_0000000140095AF0(pString, 0x2D - pString->nSize, 0);
    sub_00000001413AF9E0(pString->pData, pString->nSize);
    unsigned long long nPos = Find_1413AFC60(pString, '\0', 0);
    if (nPos != npos_1413AFC60)
        Resize_1413AFC60(pString, nPos + 1);
}
