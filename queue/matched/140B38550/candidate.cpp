// Copies up to 64 characters of the text, ends them with a line break and returns the length.
// 0x0000000140B38550
unsigned long long sub_0000000140B38550(char* pDest, const char* pText)
{
    unsigned long long nLength = 0;
    for (; nLength < 64; ++nLength)
    {
        pDest[nLength] = *pText;
        if (!*pText++)
            break;
    }
    pDest[nLength] = '\n';
    return nLength + 1;
}
