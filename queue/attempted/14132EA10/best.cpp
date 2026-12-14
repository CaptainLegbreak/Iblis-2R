extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
void* sub_0000000141585E48(unsigned long long nSize);   // 0x0000000141585E48

// An owned C string: its own heap copy of the text, or null.
struct CString_14132EA10
{
    char* pText;   // 0x00

    CString_14132EA10& operator=(const char* szText);
};

// Replaces the text with a copy of szText (or with nothing when it is null); assigning its own buffer does nothing.
// 0x000000014132EA10
CString_14132EA10& CString_14132EA10::operator=(const char* szText)
{
    if (pText != szText)
    {
        if (pText)
            sub_000000014157AA04(pText);
        pText = 0;
        if (szText)
        {
            const char* pEnd = szText;
            while (*pEnd)
                ++pEnd;
            unsigned long long nLength = pEnd - szText;
            pText = (char*)sub_0000000141585E48(nLength + 1);
            if (pText)
                memcpy(pText, szText, nLength + 1);
        }
    }
    return *this;
}
