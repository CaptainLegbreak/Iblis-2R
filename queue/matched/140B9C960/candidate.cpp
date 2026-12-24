struct Text_140B9C960
{
    const char* pText;                      // 0x00
    int nLength;                            // 0x08
};

// Same shape as pcre_exec(code, extra, subject, length, start offset, options, ovector, ovector size).
int sub_000000014125FAE0(const void* pCode, const void* pExtra, const char* pSubject, int nLength, int nStartOffset, int nOptions, int* pOffsets, int nOffsets);   // 0x000000014125FAE0

struct Owner_140B9C960
{
    char pad00[0x90];
    void** ppPatterns;                      // 0x90
    unsigned long long nPatterns;           // 0x98
};

// Returns true when any of the patterns matches the text.
// 0x0000000140B9C960
bool sub_0000000140B9C960(Owner_140B9C960* pThis, const Text_140B9C960* pText)
{
    void** ppEnd = pThis->ppPatterns + pThis->nPatterns;
    for (void** ppPattern = pThis->ppPatterns; ppPattern != ppEnd; ++ppPattern)
    {
        if (sub_000000014125FAE0(*ppPattern, 0, pText->pText, pText->nLength, 0, 0, 0, 0) >= 0)
            return true;
    }
    return false;
}
