struct StringData_1407E4EC0
{
    void* pVTable;                          // 0x00
    long volatile nRefs;                    // 0x08
    int nPad0C;                             // 0x0C
    int nLength;                            // 0x10: length in the low 30 bits, a negative value keeps the text on the heap
    char* pHeap;                            // 0x18
    char aInline[8];                        // 0x20

    char* GetText()
    {
        return nLength >= 0 ? aInline : pHeap;
    }
};

struct String_1407E4EC0
{
    StringData_1407E4EC0* pShared;

    char* GetText()
    {
        return pShared ? pShared->GetText() : nullptr;
    }
};

void sub_00000001407E4FE0(String_1407E4EC0* pString);   // 0x00000001407E4FE0

extern unsigned char g_0000000141DE7930[256];   // 0x0000000141DE7930

// Resolves backslash escapes in place (a table maps the escaped byte; bytes it doesn't know stay as they are),
// after making the text unshared, then fixes up the stored length.
// 0x00000001407E4EC0
String_1407E4EC0* sub_00000001407E4EC0(String_1407E4EC0* pString)
{
    char* szText = pString->GetText();
    if (szText && *szText)
    {
        sub_00000001407E4FE0(pString);
        char* pBegin = pString->pShared->GetText();
        char* pWrite = pBegin;
        while (*pWrite && *pWrite != '\\')
            ++pWrite;
        const char* pRead = pWrite;
        for (char c = *pRead; c; c = *pRead, ++pWrite)
        {
            ++pRead;
            if (c != '\\')
            {
                *pWrite = c;
            }
            else
            {
                unsigned char nEscaped = *pRead;
                if (!nEscaped)
                    break;
                unsigned char nMapped = g_0000000141DE7930[nEscaped];
                ++pRead;
                *pWrite = nMapped ? nMapped : nEscaped;
            }
        }
        *pWrite = 0;
        int nNewLength = (int)(pWrite - pBegin);

        StringData_1407E4EC0* pData = pString->pShared;
        char* pText = pData->GetText();
        unsigned int nLength = pData->nLength & 0x3FFFFFFF;
        int nExtra = nLength - nNewLength;
        if (nExtra > 1)
        {
            for (unsigned long long i = nExtra - 1; i; --i)
            {
                --nLength;
                pText[nLength] = 0;
            }
        }
        pData->nLength = (pData->nLength & 0xC0000000) | (nNewLength & 0x3FFFFFFF);
    }
    return pString;
}
