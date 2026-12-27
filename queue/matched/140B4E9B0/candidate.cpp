// Appends a number to a text buffer as decimal digits, with zeros in front up to the asked width. The length keeps
// growing past the end of the buffer, so the caller can see how much room the text needs.

struct TextBuffer_140B4E9B0
{
    char* pText;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nLength;             // 0x10

    void Append(char ch)
    {
        if (nLength < nSize)
            pText[nLength] = ch;
        ++nLength;
    }

    void Append(const char* sz)
    {
        while (*sz)
        {
            const char ch = *sz;
            ++sz;
            Append(ch);
        }
    }
};

// 0x0000000140B4E9B0
void sub_0000000140B4E9B0(TextBuffer_140B4E9B0* pBuffer, int nValue, int nWidth)
{
    char szDigits[0x20];
    char* pAt = &szDigits[sizeof(szDigits) - 1];
    *pAt = 0;
    do
    {
        *--pAt = (char)(nValue % 10 + '0');
        nValue /= 10;
    } while (nValue);
    for (int nDigits = (int)(&szDigits[sizeof(szDigits) - 1] - pAt); nDigits < nWidth; ++nDigits)
        pBuffer->Append('0');
    pBuffer->Append(pAt);
}
