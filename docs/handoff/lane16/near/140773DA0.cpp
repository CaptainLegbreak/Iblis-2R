struct StringData_140773DA0
{
    void* pVTable;                          // 0x00
    long volatile nRefs;                    // 0x08
    int nPad0C;                             // 0x0C
    int nLength;                            // 0x10: length in the low 30 bits, a negative value keeps the text on the heap
    char aPad14[0xC];
    char aInline[8];                        // 0x20: the characters, or the address of them

    char* GetText()
    {
        char* p = aInline;
        if (nLength < 0)
            p = *(char**)p;
        return p;
    }
};

// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_140773DA0(const StringData_140773DA0* p)
{
    const char* pText = nullptr;
    if (p)
    {
        pText = p->aInline;
        if (p->nLength < 0)
            pText = *(const char* const*)pText;
    }
    return pText;
}
// Tells whether a shared text has any characters.
__forceinline bool HasText_140773DA0(const StringData_140773DA0* p)
{
    const char* pText = Data_140773DA0(p);
    int nHas = 0;
    if (pText && *pText)
        nHas = 1;
    return nHas != 0;
}
struct String_140773DA0
{
    StringData_140773DA0* pShared;

    char* GetText()
    {
        return pShared ? pShared->GetText() : nullptr;
    }
};

void sub_0000000140773EC0(String_140773DA0* pString);   // 0x0000000140773EC0

extern unsigned char g_0000000141CF8720[256];   // 0x0000000141CF8720

__forceinline char Next_140773DA0(const char*& p) { char c = *p; ++p; return c; }
__forceinline char Take_140773DA0(const char** p) { char c = **p; ++*p; return c; }
__forceinline unsigned char Map_140773DA0(unsigned char c) { unsigned char n = g_0000000141CF8720[c]; return n == 0 ? c : n; }
__forceinline unsigned char Esc_140773DA0(const char*& p) { unsigned char c = *p; if (c) { unsigned char n = g_0000000141CF8720[c]; ++p; return n == 0 ? c : n; } return 0; }

// Resolves backslash escapes in place (a table maps the escaped byte; bytes it doesn't know stay as they are),
// after making the text unshared, then fixes up the stored length.
// 0x0000000140773DA0
String_140773DA0* sub_0000000140773DA0(String_140773DA0* pString)
{
    if (HasText_140773DA0(pString->pShared))
    {
        sub_0000000140773EC0(pString);
        char* pBegin = pString->pShared->GetText();
        char* pWrite = pBegin;
        while (*pWrite && *pWrite != '\\')
            ++pWrite;
        const char* pRead = pWrite;
        for (char c = *pRead; c; c = *pRead)
        {
            ++pRead;
            if (c != '\\')
            {
                *pWrite++ = c;
            }
            else
            {
                unsigned char nEscaped = *pRead;
                if (!nEscaped)
                    break;
                ++pRead;
                *pWrite++ = Map_140773DA0(nEscaped);
            }
        }
        *pWrite = 0;
        int nNewLength = (int)(pWrite - pBegin);

        StringData_140773DA0* pData = pString->pShared;
        char* pText = pData->GetText();
        unsigned int nLength = pData->nLength & 0x3FFFFFFF;
        int nExtra = nLength - nNewLength;
        while (nExtra > 1)
        {
            pText[--nLength] = 0;
            --nExtra;
        }
        pData->nLength = (pData->nLength & 0xC0000000) | (nNewLength & 0x3FFFFFFF);
    }
    return pString;
}
