#include <cstring>

struct String_14005CEA0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

void sub_000000014005CEA0(String_14005CEA0* pString, unsigned long long nRequired);   // 0x000000014005CEA0

inline bool IsUpper(char c)
{
    return (unsigned char)(c - 'A') <= 'Z' - 'A';
}

inline bool IsLower(char c)
{
    return (unsigned char)(c - 'a') <= 'z' - 'a';
}

inline bool IsDigit(char c)
{
    return (unsigned char)(c - '0') <= 9;
}

inline char ToLower(char c)
{
    return IsUpper(c) ? c + ('a' - 'A') : c;
}

inline void PushBack(String_14005CEA0* pString, char c)
{
    unsigned long long nSize = pString->nSize;
    sub_000000014005CEA0(pString, nSize + 1);
    pString->pData[pString->nSize] = c;
    pString->pData[nSize + 1] = '\0';
    pString->nSize = nSize + 1;
}

inline void PopBack(String_14005CEA0* pString)
{
    unsigned long long nSize = pString->nSize - 1;
    pString->pData[nSize] = '\0';
    pString->nSize = nSize;
}

// Appends a name to the string in lower case with words separated by underscores: trailing spaces and closing
// parentheses are dropped, other punctuation becomes an underscore (apostrophes are dropped), and an underscore goes
// before each capital letter and between a letter and a digit.
// 0x00000001404ABB60
void sub_00000001404ABB60(const char* szName, String_14005CEA0* pOut)
{
    unsigned long long nLength = strlen(szName);
    for (const char* pEnd = szName + nLength - 1; *pEnd == ' ' || *pEnd == ')'; --pEnd)
        --nLength;

    for (unsigned long long i = 0; i < nLength; ++i)
    {
        PushBack(pOut, ToLower(szName[i]));
        char c = szName[i];
        if (!IsLower(c) && !IsUpper(c) && !IsDigit(c))
        {
            PopBack(pOut);
            if (szName[i] != '\'')
                PushBack(pOut, '_');
        }
        else if (i + 1 < nLength)
        {
            char cNext = szName[i + 1];
            if (IsUpper(cNext) || (!IsDigit(c) && IsDigit(cNext)))
                PushBack(pOut, '_');
        }
    }
}
