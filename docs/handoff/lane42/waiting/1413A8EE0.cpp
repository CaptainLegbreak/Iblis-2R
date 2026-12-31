// iblis: lang:c
// Waits for the owner: the original function is compiled without optimization, which needs `#pragma optimize("", off)`,
// and AGENTS.md forbids that without a yes. With it this source gives the same 2,953 bytes.
#include <string.h>

typedef struct VariantEntry VariantEntry;
typedef struct ExtensionEntry ExtensionEntry;
typedef struct LanguageTag LanguageTag;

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

void* sub_00000001413A52A0(unsigned long long nSize);   // 0x00000001413A52A0
// iblis: differs it is the allocator, so it takes a size
void sub_0000000140A76ED0(void* pBlock);   // 0x0000000140A76ED0
void sub_00000001413A7E50(LanguageTag* pTag);   // 0x00000001413A7E50
// iblis: differs the record it clears is the language tag that is described here
void sub_00000001413A9A70(LanguageTag* pTag);   // 0x00000001413A9A70
// iblis: differs what it frees is the language tag that is described here in full; the verified unit knows only its lists
int sub_00000001413A6740(const char* str1, const char* str2);   // 0x00000001413A6740
char* sub_00000001413A66C0(char* szText);   // 0x00000001413A66C0
char* sub_00000001413A6700(char* szText);   // 0x00000001413A6700
char sub_00000001413A6680(char c);   // 0x00000001413A6680
// iblis: differs the caller widens the answer as a signed char
char sub_00000001413A66A0(char c);   // 0x00000001413A66A0
// iblis: differs the caller widens the answer as a signed char
signed char sub_00000001413A7900(const char* pText, int nLength);   // 0x00000001413A7900
// iblis: differs the caller widens the answer as a signed char
signed char sub_00000001413A7960(const char* pText, int nLength);   // 0x00000001413A7960
// iblis: differs the caller widens the answer as a signed char
signed char sub_00000001413A79B0(const char* pText, int nLength);   // 0x00000001413A79B0
// iblis: differs the caller widens the answer as a signed char
signed char sub_00000001413A7A00(const char* pText, int nLength);   // 0x00000001413A7A00
// iblis: differs the caller widens the answer as a signed char
signed char sub_00000001413A7A80(const char* pText, int nLength);   // 0x00000001413A7A80
// iblis: differs the caller widens the answer as a signed char
signed char sub_00000001413A7B20(const char* pText, int nLength);   // 0x00000001413A7B20
// iblis: differs the caller widens the answer as a signed char
signed char sub_00000001413A7B80(const char* pText, int nLength);   // 0x00000001413A7B80
// iblis: differs the caller widens the answer as a signed char
signed char sub_00000001413A7BD0(const char* pText, int nLength);   // 0x00000001413A7BD0
// iblis: differs the caller widens the answer as a signed char
signed char sub_00000001413A7C30(VariantEntry** ppFirst, VariantEntry* pVariant);   // 0x00000001413A7C30
// iblis: differs the caller widens the answer as a signed char, and the list is the tag's list of variants
signed char sub_00000001413A7CA0(ExtensionEntry** ppFirst, ExtensionEntry* pExtension, signed char bToBcp);   // 0x00000001413A7CA0
// iblis: differs the caller widens the answer as a signed char, and the list is the tag's list of extensions
int strncmp(const char* pszLeft, const char* pszRight, size_t nCount);   // 0x00000001414F3870

// 0x0000000141626FB0
extern const char* const g_0000000141626FB0[];   // pairs of an old irregular tag and its replacement, ended by a null
// 0x0000000141627160
extern const char g_0000000141627160[];   // "lvariant", what starts a variant inside the private use part

// Which kinds of part may follow.
enum
{
    kLanguage = 0x0001,
    kExtLang = 0x0002,
    kScript = 0x0004,
    kRegion = 0x0008,
    kVariant = 0x0010,
    kExtension = 0x0020,
    kExtensionValue = 0x0040,
    kPrivateUse = 0x0080
};

// The original function is not optimized at all, unlike those around it.
#pragma optimize("", off)

// Takes a BCP 47 language tag apart, up to the first part that is malformed. Returns the pieces, and through pnParsed
// how much of the tag was understood.
// 0x00000001413A8EE0
LanguageTag* sub_00000001413A8EE0(const char* pszTag, int nTagLength, int* pnParsed, int* pStatus)
{
    LanguageTag* t;
    char* pBuffer;
    short nNext;
    char* pPart;
    char* pNext;
    char* pLastGood;
    int nPart;
    int nExtLang;
    ExtensionEntry* pExtension;
    char* pValue;
    char* pValueEnd;
    int i;
    signed char bPrivateUseVariant = 0;
    int nReplaced = 0;

    if (pnParsed != NULL)
        *pnParsed = 0;

    if (*pStatus > 0)
        return NULL;

    if (nTagLength < 0)
        nTagLength = (int)strlen(pszTag);

    pBuffer = (char*)sub_00000001413A52A0(nTagLength + 1);
    if (pBuffer == NULL)
    {
        *pStatus = 7;
        return NULL;
    }
    memcpy(pBuffer, pszTag, nTagLength);
    *(pBuffer + nTagLength) = 0;

    t = (LanguageTag*)sub_00000001413A52A0(sizeof(LanguageTag));
    if (t == NULL)
    {
        sub_0000000140A76ED0(pBuffer);
        *pStatus = 7;
        return NULL;
    }
    sub_00000001413A7E50(t);
    t->pBuffer = pBuffer;

    if (nTagLength < 2)
        return t;

    // Some old irregular tags have a replacement.
    for (i = 0; g_0000000141626FB0[i] != NULL; i += 2)
    {
        if (sub_00000001413A6740(g_0000000141626FB0[i], pBuffer) == 0)
        {
            int nNewLength;

            nReplaced = nTagLength;
            nNewLength = (int)strlen(g_0000000141626FB0[i + 1]);
            if (nTagLength < nNewLength)
            {
                sub_0000000140A76ED0(pBuffer);
                pBuffer = (char*)sub_00000001413A52A0(nNewLength + 1);
                if (pBuffer == NULL)
                {
                    *pStatus = 7;
                    sub_00000001413A9A70(t);
                    return NULL;
                }
                t->pBuffer = pBuffer;
                nTagLength = nNewLength;
            }
            strcpy(t->pBuffer, g_0000000141626FB0[i + 1]);
            break;
        }
    }

    nNext = kLanguage | kPrivateUse;
    pNext = pLastGood = pBuffer;
    nExtLang = 0;
    pExtension = NULL;
    pValue = NULL;
    pValueEnd = NULL;

    while (pNext)
    {
        char* pSeparator;

        pPart = pNext;

        pSeparator = pPart;
        while (*pSeparator)
        {
            if (*pSeparator == '-')
                break;
            pSeparator++;
        }
        if (*pSeparator == 0)
            pNext = NULL;
        else
            pNext = pSeparator + 1;
        nPart = (int)(pSeparator - pPart);

        if (nNext & kLanguage)
        {
            if (sub_00000001413A7900(pPart, nPart))
            {
                *pSeparator = 0;
                t->pszLanguage = sub_00000001413A66C0(pPart);
                pLastGood = pSeparator;
                nNext = kExtLang | kScript | kRegion | kVariant | kExtension | kPrivateUse;
                continue;
            }
        }
        if (nNext & kExtLang)
        {
            if (sub_00000001413A7960(pPart, nPart))
            {
                *pSeparator = 0;
                t->apszExtLang[nExtLang++] = sub_00000001413A66C0(pPart);
                pLastGood = pSeparator;
                if (nExtLang < 3)
                    nNext = kExtLang | kScript | kRegion | kVariant | kExtension | kPrivateUse;
                else
                    nNext = kScript | kRegion | kVariant | kExtension | kPrivateUse;
                continue;
            }
        }
        if (nNext & kScript)
        {
            if (sub_00000001413A79B0(pPart, nPart))
            {
                char* p = pPart;

                *pSeparator = 0;

                *p = sub_00000001413A6680(*p);
                p++;
                for (; *p; p++)
                    *p = sub_00000001413A66A0(*p);

                t->pszScript = pPart;
                pLastGood = pSeparator;
                nNext = kRegion | kVariant | kExtension | kPrivateUse;
                continue;
            }
        }
        if (nNext & kRegion)
        {
            if (sub_00000001413A7A00(pPart, nPart))
            {
                *pSeparator = 0;
                t->pszRegion = sub_00000001413A6700(pPart);
                pLastGood = pSeparator;
                nNext = kVariant | kExtension | kPrivateUse;
                continue;
            }
        }
        if (nNext & kVariant)
        {
            if (sub_00000001413A7A80(pPart, nPart) || (bPrivateUseVariant && sub_00000001413A7B20(pPart, nPart)))
            {
                VariantEntry* pVariant;
                signed char bAdded;

                pVariant = (VariantEntry*)sub_00000001413A52A0(sizeof(VariantEntry));
                if (pVariant == NULL)
                {
                    *pStatus = 7;
                    goto error;
                }
                *pSeparator = 0;
                pVariant->pszVariant = sub_00000001413A6700(pPart);
                bAdded = sub_00000001413A7C30(&(t->pVariants), pVariant);
                if (!bAdded)
                {
                    sub_0000000140A76ED0(pVariant);
                    break;
                }
                pLastGood = pSeparator;
                nNext = kVariant | kExtension | kPrivateUse;
                continue;
            }
        }
        if (nNext & kExtension)
        {
            if (sub_00000001413A7B80(pPart, nPart))
            {
                if (pExtension != NULL)
                {
                    if (pValue == NULL || pValueEnd == NULL)
                    {
                        sub_0000000140A76ED0(pExtension);
                        pExtension = NULL;
                        break;
                    }

                    *pValueEnd = 0;
                    pExtension->pszValue = sub_00000001413A66C0(pValue);

                    if (sub_00000001413A7CA0(&(t->pExtensions), pExtension, 0))
                    {
                        pLastGood = pValueEnd;
                    }
                    else
                    {
                        sub_0000000140A76ED0(pExtension);
                        pExtension = NULL;
                        break;
                    }
                }

                pExtension = (ExtensionEntry*)sub_00000001413A52A0(sizeof(ExtensionEntry));
                if (pExtension == NULL)
                {
                    *pStatus = 7;
                    goto error;
                }
                *pSeparator = 0;
                pExtension->pszKey = sub_00000001413A66C0(pPart);
                pExtension->pszValue = NULL;

                pValue = NULL;
                pValueEnd = NULL;

                nNext = kExtensionValue;
                continue;
            }
        }
        if (nNext & kExtensionValue)
        {
            if (sub_00000001413A7BD0(pPart, nPart))
            {
                if (pValue == NULL)
                    pValue = pPart;

                pValueEnd = pSeparator;
                nNext = kExtension | kExtensionValue | kPrivateUse;
                continue;
            }
        }
        if (nNext & kPrivateUse)
        {
            if (sub_00000001413A66A0(*pPart) == 'x')
            {
                char* pPrivateUse;

                if (pExtension != NULL)
                {
                    if (pValue == NULL || pValueEnd == NULL)
                    {
                        sub_0000000140A76ED0(pExtension);
                        pExtension = NULL;
                        break;
                    }
                    else
                    {
                        *pValueEnd = 0;
                        pExtension->pszValue = sub_00000001413A66C0(pValue);

                        if (sub_00000001413A7CA0(&(t->pExtensions), pExtension, 0))
                        {
                            pLastGood = pValueEnd;
                            pExtension = NULL;
                        }
                        else
                        {
                            sub_0000000140A76ED0(pExtension);
                            pExtension = NULL;
                            break;
                        }
                    }
                }

                if (pNext == NULL)
                    break;
                pPrivateUse = pNext;

                while (pNext)
                {
                    pPart = pNext;
                    pSeparator = pPart;
                    while (*pSeparator)
                    {
                        if (*pSeparator == '-')
                            break;
                        pSeparator++;
                    }
                    if (*pSeparator == 0)
                        pNext = NULL;
                    else
                        pNext = pSeparator + 1;
                    nPart = (int)(pSeparator - pPart);

                    if (strncmp(pPart, g_0000000141627160, strlen(g_0000000141627160)) == 0)
                    {
                        *pSeparator = 0;
                        nNext = kVariant;
                        bPrivateUseVariant = 1;
                        break;
                    }
                    else if (sub_00000001413A7B20(pPart, nPart))
                    {
                        pLastGood = pSeparator;
                    }
                    else
                    {
                        break;
                    }
                }

                if (nNext == kVariant)
                    continue;

                if (pLastGood - pPrivateUse > 0)
                {
                    *pLastGood = 0;
                    t->pszPrivateUse = sub_00000001413A66C0(pPrivateUse);
                }
                break;
            }
            break;
        }

        break;
    }

    if (pExtension != NULL)
    {
        if (pValue == NULL || pValueEnd == NULL)
        {
            sub_0000000140A76ED0(pExtension);
        }
        else
        {
            *pValueEnd = 0;
            pExtension->pszValue = sub_00000001413A66C0(pValue);
            if (sub_00000001413A7CA0(&(t->pExtensions), pExtension, 0))
                pLastGood = pValueEnd;
            else
                sub_0000000140A76ED0(pExtension);
        }
    }

    if (pnParsed != NULL)
        *pnParsed = (nReplaced > 0) ? nReplaced : (int)(pLastGood - t->pBuffer);

    return t;

error:
    sub_00000001413A9A70(t);
    return NULL;
}
