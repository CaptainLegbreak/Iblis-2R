// Writes a number into a buffer of nCapacity characters with at least nMinWidth digits, terminates it when there is room,
// and returns the length.
static __forceinline int WriteNumber(wchar_t* pBuffer, int nCapacity, unsigned int nValue, unsigned int nRadix, int nMinWidth)
{
    int nLength = 0;
    int nDigit;
    int j;
    wchar_t cTemp;

    do
    {
        nDigit = (int)(nValue % nRadix);
        pBuffer[nLength++] = (wchar_t)(nDigit <= 9 ? (0x0030 + nDigit) : (0x0030 + nDigit + 7));
        nValue = nValue / nRadix;
    } while (nValue && nLength < nCapacity);

    while (nLength < nMinWidth)
        pBuffer[nLength++] = (wchar_t)0x0030;

    if (nLength < nCapacity)
        pBuffer[nLength] = (wchar_t)0x0000;

    for (j = 0; j < (nLength / 2); j++)
    {
        cTemp = pBuffer[(nLength - 1) - j];
        pBuffer[(nLength - 1) - j] = pBuffer[j];
        pBuffer[j] = cTemp;
    }
    return nLength;
}

// Writes nValue in decimal into pBuffer (at most 64 characters), terminates it when there is room, and returns the length.
// 0x00000001413AA070
int sub_00000001413AA070(wchar_t* pBuffer, int, unsigned int nValue)
{
    return WriteNumber(pBuffer, 64, nValue, 10, 0);
}
