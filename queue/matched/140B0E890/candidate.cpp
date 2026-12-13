// UTF-16 reader: remembers the current position and returns the code point there (a surrogate pair combined), or 0xFFFF at the end.
struct Utf16Reader140B0E890
{
    char unk0x00[0x0C];
    int nCurrent;                 // 0x0C
    int nPosition;                // 0x10
    int nLength;                  // 0x14
    const unsigned short* pText;  // 0x18
};

// 0x0000000140B0E890
int sub_0000000140B0E890(Utf16Reader140B0E890* pThis)
{
    int nPosition = pThis->nPosition;
    int nLength = pThis->nLength;
    pThis->nCurrent = nPosition;
    if (nPosition < nLength)
    {
        int nChar = pThis->pText[nPosition];
        if ((nChar & 0xFFFFFC00) == 0xD800 && nPosition + 1 != nLength)
        {
            int nLow = pThis->pText[nPosition + 1];
            if ((nLow & 0xFFFFFC00) == 0xDC00)
                nChar = ((nChar - 0xD7F7) << 10) + nLow;
        }
        return nChar;
    }
    return 0xFFFF;
}
