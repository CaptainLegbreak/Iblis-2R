#include <string.h>

struct VariantEntry
{
    const char* pszVariant;         // 0x00
    VariantEntry* pNext;            // 0x08
};

struct ExtensionEntry
{
    const char* pszKey;             // 0x00
    const char* pszValue;           // 0x08
    ExtensionEntry* pNext;          // 0x10
};

// A BCP 47 language tag taken apart; the strings point into pBuffer.
struct LanguageTag
{
    char* pBuffer;                  // 0x00
    const char* pszLanguage;        // 0x08
    const char* apszExtLang[3];     // 0x10
    const char* pszScript;          // 0x28
    const char* pszRegion;          // 0x30
    VariantEntry* pVariants;        // 0x38
    ExtensionEntry* pExtensions;    // 0x40
    const char* pszPrivateUse;      // 0x48
    const char* pszGrandfathered;   // 0x50
};

LanguageTag* sub_00000001413A8EE0(const char* pszTag, int nTagLength, int* pnParsed, int* pStatus);   // 0x00000001413A8EE0
int sub_00000001413A8900(const LanguageTag* pTag, char* pszAppendAt, int nCapacity, int* pStatus);   // 0x00000001413A8900
void sub_00000001413A9A70(LanguageTag* pTag);   // 0x00000001413A9A70
// iblis: differs what it frees is the language tag that is described here in full; the verified unit knows only its lists

// 0x0000000141626F44
extern const char g_0000000141626F44[4];   // "und", an undetermined language

static const int kCapacity = 157;

static __forceinline int Min(int a, int b)
{
    return a > b ? b : a;
}

static __forceinline char ToUpperAscii(char c)
{
    if ('a' <= c && c <= 'z')
        c = (char)(c + ('A' - 'a'));
    return c;
}

static int GetExtLangSize(const LanguageTag* pTag)
{
    int nSize = 0;
    int i;
    for (i = 0; i < 3; i++)
    {
        if (pTag->apszExtLang[i])
            nSize++;
    }
    return nSize;
}

static int GetVariantsSize(const LanguageTag* pTag)
{
    int nSize = 0;
    VariantEntry* pCurrent = pTag->pVariants;
    while (true)
    {
        if (pCurrent == nullptr)
            break;
        nSize++;
        pCurrent = pCurrent->pNext;
    }
    return nSize;
}

static const char* GetVariant(const LanguageTag* pTag, int nIndex)
{
    const char* pszVariant = nullptr;
    VariantEntry* pCurrent = pTag->pVariants;
    int i = 0;
    while (pCurrent)
    {
        if (i == nIndex)
        {
            pszVariant = pCurrent->pszVariant;
            break;
        }
        pCurrent = pCurrent->pNext;
        i++;
    }
    return pszVariant;
}

static int GetExtensionsSize(const LanguageTag* pTag)
{
    int nSize = 0;
    ExtensionEntry* pCurrent = pTag->pExtensions;
    while (true)
    {
        if (pCurrent == nullptr)
            break;
        nSize++;
        pCurrent = pCurrent->pNext;
    }
    return nSize;
}

// Ends a string that was written into a buffer, and reports when it or its end did not fit.
static __forceinline int TerminateChars(char* pszTo, int nCapacity, int nLength, int* pStatus)
{
    if (pStatus != nullptr && *pStatus <= 0)
    {
        if (nLength < 0)
        {
        }
        else if (nLength < nCapacity)
        {
            pszTo[nLength] = 0;
            if (*pStatus == -124)
                *pStatus = 0;
        }
        else if (nLength == nCapacity)
        {
            *pStatus = -124;
        }
        else
        {
            *pStatus = 15;
        }
    }
    return nLength;
}

// Turns a BCP 47 language tag such as "sr-Latn-RS" into a locale name such as "sr_Latn_RS" in a buffer of 157
// characters, and returns the length of the name.
// 0x00000001413A9B70
int sub_00000001413A9B70(const char* pszTag, char* pszLocale, int, int* pnParsed, int* pStatus)
{
    LanguageTag* pTag;
    int nResult = 0;
    const char* pszPart;
    const char* p;
    int nLength;
    int i, n;
    signed char bNoRegion = 1;

    pTag = sub_00000001413A8EE0(pszTag, -1, pnParsed, pStatus);
    if (*pStatus > 0)
        return 0;

    pszPart = GetExtLangSize(pTag) > 0 ? pTag->apszExtLang[0] : pTag->pszLanguage;
    if (strcmp(pszPart, g_0000000141626F44) != 0)
    {
        nLength = (int)strlen(pszPart);
        if (nLength > 0)
        {
            memcpy(pszLocale, pszPart, Min(nLength, kCapacity - nResult));
            nResult += nLength;
        }
    }

    pszPart = pTag->pszScript;
    nLength = (int)strlen(pszPart);
    if (nLength > 0)
    {
        if (nResult < kCapacity)
            *(pszLocale + nResult) = '_';
        nResult++;
        p = pszPart;
        while (*p)
        {
            if (nResult < kCapacity)
            {
                if (p == pszPart)
                    *(pszLocale + nResult) = ToUpperAscii(*p);
                else
                    *(pszLocale + nResult) = *p;
            }
            nResult++;
            p++;
        }
    }

    pszPart = pTag->pszRegion;
    nLength = (int)strlen(pszPart);
    if (nLength > 0)
    {
        if (nResult < kCapacity)
            *(pszLocale + nResult) = '_';
        nResult++;
        p = pszPart;
        while (*p)
        {
            if (nResult < kCapacity)
                *(pszLocale + nResult) = ToUpperAscii(*p);
            nResult++;
            p++;
        }
        bNoRegion = 0;
    }

    n = GetVariantsSize(pTag);
    if (n > 0)
    {
        if (bNoRegion)
        {
            if (nResult < kCapacity)
                *(pszLocale + nResult) = '_';
            nResult++;
        }
        for (i = 0; i < n; i++)
        {
            pszPart = GetVariant(pTag, i);
            if (nResult < kCapacity)
                *(pszLocale + nResult) = '_';
            nResult++;
            p = pszPart;
            while (*p)
            {
                if (nResult < kCapacity)
                    *(pszLocale + nResult) = ToUpperAscii(*p);
                nResult++;
                p++;
            }
        }
    }

    n = GetExtensionsSize(pTag);
    pszPart = pTag->pszPrivateUse;
    if (n > 0 || strlen(pszPart) > 0)
    {
        if (nResult == 0 && n > 0)
        {
            if (nResult < kCapacity)
                memcpy(pszLocale + nResult, g_0000000141626F44, Min(3, kCapacity - nResult));
            nResult += 3;
        }
        nLength = sub_00000001413A8900(pTag, pszLocale + nResult, kCapacity - nResult, pStatus);
        nResult += nLength;
    }

    sub_00000001413A9A70(pTag);
    return TerminateChars(pszLocale, kCapacity, nResult, pStatus);
}
