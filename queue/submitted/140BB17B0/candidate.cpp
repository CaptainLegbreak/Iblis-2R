// Writes nValue in decimal at szBuffer (most significant digit first, recursively), keeping a terminator
// after the last digit when there is room. Returns the number of digits written.
// 0x0000000140BB17B0
unsigned long long sub_0000000140BB17B0(char* szBuffer, unsigned long long nSize, unsigned int nValue)
{
    unsigned long long nPos = 0;
    unsigned int nHigh = nValue / 10;
    if (nHigh)
    {
        nPos = sub_0000000140BB17B0(szBuffer, nSize, nHigh);
        nValue -= nHigh * 10;
    }
    if (nPos < nSize)
        szBuffer[nPos] = (char)('0' + nValue);
    ++nPos;
    if (nPos < nSize)
        szBuffer[nPos] = 0;
    return nPos;
}
