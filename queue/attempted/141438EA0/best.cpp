// Writes nValue in decimal into pBuffer (at most 64 characters), terminates it when there is room, and returns the length.
// 0x0000000141438EA0
int sub_0000000141438EA0(wchar_t* pBuffer, int nUnused, unsigned int nValue)
{
    int nLength = 0;
    long long i = 0;
    do
    {
        unsigned int nQuotient = nValue / 10;
        nValue %= 10;
        pBuffer[i] = (wchar_t)(((int)nValue > 9 ? 'A' - 10 : '0') + nValue);
        nValue = nQuotient;
        ++nLength;
        ++i;
    } while (nValue && i < 64);
    if (nLength < 64)
        pBuffer[nLength] = 0;
    for (long long j = 0; j < nLength / 2; ++j)
    {
        wchar_t c = pBuffer[nLength - j - 1];
        pBuffer[nLength - j - 1] = pBuffer[j];
        pBuffer[j] = c;
    }
    return nLength;
}
