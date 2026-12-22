extern "C" unsigned long long __cdecl strlen(const char* pString);
#pragma intrinsic(strlen)

struct Entry_140B84B00
{
    char a00[8];
    const char* szThird;        // 0x08
    char a10[8];
    const char* szFirst;        // 0x18
    char a20[8];
    const char* szSecond;       // 0x28
    char a30[0x24];
    int nOrder;                 // 0x54
};

inline unsigned long long Length_140B84B00(const char* szText)
{
    return szText ? strlen(szText) : 0;
}

// Sort comparison: longer first names first, then longer second and third names, then the larger order value.
// 0x0000000140B84B00
int sub_0000000140B84B00(const Entry_140B84B00* const* ppLeft, const Entry_140B84B00* const* ppRight)
{
    const Entry_140B84B00* pLeft = *ppLeft;
    const Entry_140B84B00* pRight = *ppRight;
    unsigned long long nLeft = Length_140B84B00(pLeft->szFirst);
    unsigned long long nRight = Length_140B84B00(pRight->szFirst);
    if (nLeft != nRight)
        return nLeft < nRight ? 1 : -1;
    nLeft = Length_140B84B00(pLeft->szSecond);
    nRight = Length_140B84B00(pRight->szSecond);
    if (nLeft != nRight)
        return nLeft < nRight ? 1 : -1;
    nLeft = Length_140B84B00(pLeft->szThird);
    nRight = Length_140B84B00(pRight->szThird);
    if (nLeft != nRight)
        return nLeft < nRight ? 1 : -1;
    return pRight->nOrder > pLeft->nOrder ? 1 : -1;
}
