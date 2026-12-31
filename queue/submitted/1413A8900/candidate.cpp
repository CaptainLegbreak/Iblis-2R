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

typedef void* (*AllocFn)(void* pContext, unsigned long long nSize);
typedef void (*FreeFn)(void* pContext, void* pBlock);
extern AllocFn g_0000000141E791D0;   // 0x0000000141E791D0
extern FreeFn g_0000000141E791E8;   // 0x0000000141E791E8
extern void* g_0000000141E791E0;   // 0x0000000141E791E0
extern char g_00000001416003A0[];   // 0x00000001416003A0

void* sub_00000001414F7728(unsigned long long nSize);   // 0x00000001414F7728
// iblis: differs the verified declaration is a placeholder void(); this jump thunk to the allocator takes a size and returns the block
void sub_00000001414E8158(void* pBlock);   // 0x00000001414E8158
// iblis: differs the verified declaration is a placeholder void(); this jump thunk to free takes the block

static __forceinline void* Allocate(unsigned long long nSize)
{
    if (nSize > 0)
    {
        if (g_0000000141E791D0)
            return (*g_0000000141E791D0)(g_0000000141E791E0, nSize);
        else
            return sub_00000001414F7728(nSize);
    }
    else
    {
        return (void*)g_00000001416003A0;
    }
}

static __forceinline void Free(void* pBlock)
{
    if (pBlock != g_00000001416003A0)
    {
        if (g_0000000141E791E8)
            (*g_0000000141E791E8)(g_0000000141E791E0, pBlock);
        else
            sub_00000001414E8158(pBlock);
    }
}

// Puts an extension into the list, which is kept sorted by key; 0 when the key is there already.
static __forceinline signed char AddExtension(ExtensionEntry** ppFirst, ExtensionEntry* pExtension)
{
    signed char bAdded = 1;

    if (*ppFirst == nullptr)
    {
        pExtension->pNext = nullptr;
        *ppFirst = pExtension;
    }
    else
    {
        ExtensionEntry* pPrevious;
        ExtensionEntry* pCurrent;
        int nOrder;

        pPrevious = nullptr;
        pCurrent = *ppFirst;
        while (true)
        {
            if (pCurrent == nullptr)
            {
                pPrevious->pNext = pExtension;
                pExtension->pNext = nullptr;
                break;
            }
            nOrder = strcmp(pExtension->pszKey, pCurrent->pszKey);
            if (nOrder < 0)
            {
                if (pPrevious == nullptr)
                    *ppFirst = pExtension;
                else
                    pPrevious->pNext = pExtension;
                pExtension->pNext = pCurrent;
                break;
            }
            if (nOrder == 0)
            {
                bAdded = 0;
                break;
            }
            pPrevious = pCurrent;
            pCurrent = pCurrent->pNext;
        }
    }

    return bAdded;
}

struct AttributeEntry
{
    const char* pszAttribute;       // 0x00
    AttributeEntry* pNext;          // 0x08
};

// Puts an attribute into the list, which is kept sorted; 0 when it is there already.
static __forceinline signed char AddAttribute(AttributeEntry** ppFirst, AttributeEntry* pAttribute)
{
    signed char bAdded = 1;

    if (*ppFirst == nullptr)
    {
        pAttribute->pNext = nullptr;
        *ppFirst = pAttribute;
    }
    else
    {
        AttributeEntry* pPrevious;
        AttributeEntry* pCurrent;
        int nOrder;

        pPrevious = nullptr;
        pCurrent = *ppFirst;
        while (true)
        {
            if (pCurrent == nullptr)
            {
                pPrevious->pNext = pAttribute;
                pAttribute->pNext = nullptr;
                break;
            }
            nOrder = strcmp(pAttribute->pszAttribute, pCurrent->pszAttribute);
            if (nOrder < 0)
            {
                if (pPrevious == nullptr)
                    *ppFirst = pAttribute;
                else
                    pPrevious->pNext = pAttribute;
                pAttribute->pNext = pCurrent;
                break;
            }
            if (nOrder == 0)
            {
                bAdded = 0;
                break;
            }
            pPrevious = pCurrent;
            pCurrent = pCurrent->pNext;
        }
    }

    return bAdded;
}

static __forceinline signed char IsLetter(char c)
{
    return ('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z');
}

static __forceinline signed char IsAlphaNumeric(char c)
{
    return IsLetter(c) || (c >= '0' && c <= '9');
}

static __forceinline signed char IsAlphaNumericString(const char* s, int nLength)
{
    int i;
    for (i = 0; i < nLength; i++)
    {
        if (!IsLetter(*(s + i)) && !(*(s + i) >= '0' && *(s + i) <= '9'))
            return 0;
    }
    return 1;
}

// Tells whether a part of the extension is a key: two letters or digits.
static __forceinline signed char IsKey(const char* s, int nLength)
{
    if (nLength < 0)
        nLength = (int)strlen(s);
    if (nLength == 2 && IsAlphaNumericString(s, nLength))
        return 1;
    return 0;
}

static __forceinline char ToLowerAscii(char c)
{
    if (0x41 <= c && c <= 0x5A)
        c = (char)(c + 0x20);
    return c;
}

static __forceinline void ToLowerCase(char* psz)
{
    if (psz)
    {
        do
            *psz = (char)ToLowerAscii(*psz);
        while (*(psz++));
    }
}

union Token
{
    void* pointer;
    int integer;
};

struct Element
{
    int nHash;                      // 0x00
    Token value;                    // 0x08
    Token key;                      // 0x10
};

struct HashTable
{
    Element* pElements;                         // 0x00
    int (*pKeyHasher)(const Token key);         // 0x08
};

Element* sub_00000001413A5F70(const HashTable* pTable, Token key, int nHash);   // 0x00000001413A5F70
// iblis: differs the key is a token passed by value, as the function's own unit declares it

struct KeyData
{
    const char* pszLegacyName;      // 0x00
};

struct InitOnce_0000000140A55E30
{
    long volatile nState;           // 0x00, 2 once the setup has run
    int nErrCode;                   // 0x04
};

extern InitOnce_0000000140A55E30 g_0000000141E371C0;   // 0x0000000141E371C0
extern HashTable* g_0000000141E371C8;   // 0x0000000141E371C8
bool sub_0000000140A68AA0(InitOnce_0000000140A55E30* pOnce);   // 0x0000000140A68AA0
void sub_0000000140A90620(int* pStatus);   // 0x0000000140A90620

extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nExchange, long nComparand);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchange)

// Runs the setup the first time, and gives its error every time.
static __forceinline void RunOnce(InitOnce_0000000140A55E30& tOnce, void (*pfnSetup)(int*), int& nStatus)
{
    if (nStatus > 0)
        return;
    if (_InterlockedCompareExchange(&tOnce.nState, 0, 0) != 2 && sub_0000000140A68AA0(&tOnce))
    {
        (*pfnSetup)(&nStatus);
        tOnce.nErrCode = nStatus;
        _InterlockedExchange(&tOnce.nState, 2);
    }
    else
    {
        if (tOnce.nErrCode > 0)
            nStatus = tOnce.nErrCode;
    }
}

static __forceinline void* Find(const HashTable* pTable, const void* pKey)
{
    Token key;
    key.pointer = (void*)pKey;
    return sub_00000001413A5F70(pTable, key, (*pTable->pKeyHasher)(key))->value.pointer;
}

static __forceinline const char* LookUpLegacyKey(const char* pszKey)
{
    int nStatus = 0;
    RunOnce(g_0000000141E371C0, &sub_0000000140A90620, nStatus);
    if (nStatus > 0)
        return nullptr;
    KeyData* pData = (KeyData*)Find(g_0000000141E371C8, pszKey);
    if (pData != nullptr)
        return pData->pszLegacyName;
    return nullptr;
}

static __forceinline signed char IsWellFormedKey(const char* pszKey)
{
    const char* p = pszKey;
    while (*p)
    {
        if (!IsAlphaNumeric(*p))
            return 0;
        p++;
    }
    return 1;
}

// Gives the locale keyword for a key, which is the key itself when it isn't known but well formed.
static __forceinline const char* ToLegacyKey(const char* pszKey)
{
    const char* pszLegacy = LookUpLegacyKey(pszKey);
    if (pszLegacy == nullptr)
    {
        if (IsWellFormedKey(pszKey))
            return pszKey;
    }
    return pszLegacy;
}

const char* sub_0000000140A915F0(const char* pszKey, const char* pszType);   // 0x0000000140A915F0

static __forceinline signed char IsWellFormedType(const char* pszType)
{
    const char* p = pszType;
    int nAlphaNumeric = 0;
    while (*p)
    {
        if (*p == '_' || *p == '/' || *p == '-')
        {
            if (nAlphaNumeric == 0)
                return 0;
            nAlphaNumeric = 0;
        }
        else if (IsAlphaNumeric(*p))
        {
            nAlphaNumeric++;
        }
        else
        {
            return 0;
        }
        p++;
    }
    return (nAlphaNumeric != 0);
}

// Gives the locale value for a type, which is the type itself when it isn't known but well formed.
static __forceinline const char* ToLegacyType(const char* pszKey, const char* pszType)
{
    const char* pszLegacy = sub_0000000140A915F0(pszKey, pszType);
    if (pszLegacy == nullptr)
    {
        if (IsWellFormedType(pszType))
            return pszType;
    }
    return pszLegacy;
}

// 0x0000000141626F98
extern const char g_0000000141626F98[];   // "attribute"
// 0x0000000141626F74
extern const char g_0000000141626F74[];   // "yes"
// 0x0000000141626F64
extern const char g_0000000141626F64[];   // "va"
// 0x0000000141626FA4
extern const char g_0000000141626FA4[];   // "posix"

// Turns the text of a "u" extension, "attr1-attr2-ca-gregory-va-posix", into locale keywords and adds them to a list.
// Their text goes into pBuffer. "va-posix" is reported through pbPosixVariant instead, unless that was set already.
// 0x00000001413A7E90
void sub_00000001413A7E90(const char* pszExtension, ExtensionEntry** ppAppendTo, char* pBuffer, int nBufferSize, signed char* pbPosixVariant, int* pStatus)
{
    const char* pszTag;
    const char* pszKeywords;
    signed char bVariantExists = *pbPosixVariant;

    ExtensionEntry* pFirst = nullptr;
    ExtensionEntry* pKeyword;
    ExtensionEntry* pNextKeyword;

    AttributeEntry* pFirstAttribute = nullptr;
    AttributeEntry* pAttribute;
    AttributeEntry* pNextAttribute;

    int nLength;
    int nBuffer = 0;

    char aAttributes[100];
    int nAttributes = 0;

    *pbPosixVariant = 0;

    pszTag = pszExtension;
    pszKeywords = nullptr;

    while (*pszTag)
    {
        for (nLength = 0; *(pszTag + nLength) && *(pszTag + nLength) != '-'; nLength++)
            ;

        if (IsKey(pszTag, nLength))
        {
            pszKeywords = pszTag;
            break;
        }

        pAttribute = (AttributeEntry*)Allocate(sizeof(AttributeEntry));
        if (pAttribute == nullptr)
        {
            *pStatus = 7;
            goto cleanup;
        }

        if (nLength < (int)sizeof(aAttributes) - nAttributes)
        {
            memcpy(&aAttributes[nAttributes], pszTag, nLength);
            aAttributes[nAttributes + nLength] = 0;
            pAttribute->pszAttribute = &aAttributes[nAttributes];
            nAttributes += (nLength + 1);
        }
        else
        {
            *pStatus = 1;
            goto cleanup;
        }

        if (!AddAttribute(&pFirstAttribute, pAttribute))
        {
            *pStatus = 1;
            Free(pAttribute);
            goto cleanup;
        }

        pszTag += nLength;
        if (*pszTag)
            pszTag++;
    }

    if (pFirstAttribute)
    {
        if (nAttributes > nBufferSize)
        {
            *pStatus = 1;
            goto cleanup;
        }

        pKeyword = (ExtensionEntry*)Allocate(sizeof(ExtensionEntry));
        if (pKeyword == nullptr)
        {
            *pStatus = 7;
            goto cleanup;
        }

        pKeyword->pszKey = g_0000000141626F98;
        pKeyword->pszValue = pBuffer;

        pAttribute = pFirstAttribute;
        while (pAttribute != nullptr)
        {
            pNextAttribute = pAttribute->pNext;

            if (pAttribute != pFirstAttribute)
            {
                *(pBuffer + nBuffer) = '-';
                nBuffer++;
            }

            nLength = (int)strlen(pAttribute->pszAttribute);
            memcpy(pBuffer + nBuffer, pAttribute->pszAttribute, nLength);
            nBuffer += nLength;

            pAttribute = pNextAttribute;
        }
        *(pBuffer + nBuffer) = 0;
        nBuffer++;

        if (!AddExtension(&pFirst, pKeyword))
        {
            *pStatus = 1;
            Free(pKeyword);
            goto cleanup;
        }

        pAttribute = pFirstAttribute;
        while (pAttribute != nullptr)
        {
            pNextAttribute = pAttribute->pNext;
            Free(pAttribute);
            pAttribute = pNextAttribute;
        }
        pFirstAttribute = nullptr;
    }

    if (pszKeywords)
    {
        const char* pszBcpKey = nullptr;
        const char* pszBcpType = nullptr;
        int nBcpKey = 0;
        int nBcpType = 0;
        signed char bDone = 0;

        pszTag = pszKeywords;
        while (!bDone)
        {
            const char* pszNextBcpKey = nullptr;
            int nNextBcpKey = 0;
            signed char bEmit = 0;

            if (*pszTag)
            {
                for (nLength = 0; *(pszTag + nLength) && *(pszTag + nLength) != '-'; nLength++)
                    ;

                if (IsKey(pszTag, nLength))
                {
                    if (pszBcpKey)
                    {
                        bEmit = 1;
                        pszNextBcpKey = pszTag;
                        nNextBcpKey = nLength;
                    }
                    else
                    {
                        pszBcpKey = pszTag;
                        nBcpKey = nLength;
                    }
                }
                else
                {
                    if (pszBcpType)
                    {
                        nBcpType += (nLength + 1);
                    }
                    else
                    {
                        pszBcpType = pszTag;
                        nBcpType = nLength;
                    }
                }

                pszTag += nLength;
                if (*pszTag)
                    pszTag++;
            }
            else
            {
                bEmit = 1;
                bDone = 1;
            }

            if (bEmit)
            {
                const char* pszKey = nullptr;
                const char* pszType = nullptr;

                char szKey[9];

                if (nBcpKey >= sizeof(szKey))
                {
                    *pStatus = 1;
                    goto cleanup;
                }

                strncpy(szKey, pszBcpKey, nBcpKey);
                szKey[nBcpKey] = 0;

                pszKey = ToLegacyKey(szKey);
                if (pszKey == nullptr)
                {
                    *pStatus = 1;
                    goto cleanup;
                }
                if (pszKey == szKey)
                {
                    ToLowerCase(szKey);
                    if (nBufferSize - nBuffer - 1 >= nBcpKey)
                    {
                        memcpy(pBuffer + nBuffer, szKey, nBcpKey);
                        pszKey = pBuffer + nBuffer;
                        nBuffer += nBcpKey;
                        *(pBuffer + nBuffer) = 0;
                        nBuffer++;
                    }
                    else
                    {
                        *pStatus = 15;
                        goto cleanup;
                    }
                }

                if (pszBcpType)
                {
                    char szType[128];
                    if (nBcpType >= sizeof(szType))
                    {
                        *pStatus = 1;
                        goto cleanup;
                    }

                    strncpy(szType, pszBcpType, nBcpType);
                    szType[nBcpType] = 0;

                    pszType = ToLegacyType(pszKey, szType);
                    if (pszType == nullptr)
                    {
                        *pStatus = 1;
                        goto cleanup;
                    }
                    if (pszType == szType)
                    {
                        ToLowerCase(szType);
                        if (nBufferSize - nBuffer - 1 >= nBcpType)
                        {
                            memcpy(pBuffer + nBuffer, szType, nBcpType);
                            pszType = pBuffer + nBuffer;
                            nBuffer += nBcpType;
                            *(pBuffer + nBuffer) = 0;
                            nBuffer++;
                        }
                        else
                        {
                            *pStatus = 15;
                            goto cleanup;
                        }
                    }
                }
                else
                {
                    pszType = g_0000000141626F74;
                }

                if (!bVariantExists && !strcmp(pszKey, g_0000000141626F64) && !strcmp(pszType, g_0000000141626FA4))
                {
                    *pbPosixVariant = 1;
                }
                else
                {
                    pKeyword = (ExtensionEntry*)Allocate(sizeof(ExtensionEntry));
                    if (pKeyword == nullptr)
                    {
                        *pStatus = 7;
                        goto cleanup;
                    }

                    pKeyword->pszKey = pszKey;
                    pKeyword->pszValue = pszType;

                    if (!AddExtension(&pFirst, pKeyword))
                    {
                        *pStatus = 1;
                        Free(pKeyword);
                        goto cleanup;
                    }
                }

                pszBcpKey = pszNextBcpKey;
                nBcpKey = pszNextBcpKey != nullptr ? nNextBcpKey : 0;
                pszBcpType = nullptr;
                nBcpType = 0;
            }
        }
    }

    pKeyword = pFirst;
    while (pKeyword != nullptr)
    {
        pNextKeyword = pKeyword->pNext;
        AddExtension(ppAppendTo, pKeyword);
        pKeyword = pNextKeyword;
    }

    return;

cleanup:
    pAttribute = pFirstAttribute;
    while (pAttribute != nullptr)
    {
        pNextAttribute = pAttribute->pNext;
        Free(pAttribute);
        pAttribute = pNextAttribute;
    }

    pKeyword = pFirst;
    while (pKeyword != nullptr)
    {
        pNextKeyword = pKeyword->pNext;
        Free(pKeyword);
        pKeyword = pNextKeyword;
    }
}

static __forceinline int Min(int a, int b)
{
    return a > b ? b : a;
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

static const char* GetExtensionKey(const LanguageTag* pTag, int nIndex)
{
    const char* pszKey = nullptr;
    ExtensionEntry* pCurrent = pTag->pExtensions;
    int i = 0;
    while (pCurrent)
    {
        if (i == nIndex)
        {
            pszKey = pCurrent->pszKey;
            break;
        }
        pCurrent = pCurrent->pNext;
        i++;
    }
    return pszKey;
}

static const char* GetExtensionValue(const LanguageTag* pTag, int nIndex)
{
    const char* pszValue = nullptr;
    ExtensionEntry* pCurrent = pTag->pExtensions;
    int i = 0;
    while (pCurrent)
    {
        if (i == nIndex)
        {
            pszValue = pCurrent->pszValue;
            break;
        }
        pCurrent = pCurrent->pNext;
        i++;
    }
    return pszValue;
}

// 0x000000014161ED54
extern const char g_000000014161ED54[];   // "x", the private use part of a tag

// Writes the extensions of a language tag as locale keywords, "@key=value;key=value", after "_POSIX" when the tag asks
// for that variant. Returns the length of the text.
// 0x00000001413A8900
int sub_00000001413A8900(const LanguageTag* pTag, char* pszAppendAt, int nCapacity, int* pStatus)
{
    int nResult = 0;
    int i, n;
    int nLength;
    ExtensionEntry* pFirst = nullptr;
    ExtensionEntry* pKeyword;
    const char* pszKey;
    const char* pszValue;
    char* pBuffer = nullptr;
    int nBufferSize = nCapacity;
    signed char bPosixVariant = 0;

    if (*pStatus > 0)
        return 0;

    pBuffer = (char*)Allocate(nBufferSize);
    if (pBuffer == nullptr)
    {
        *pStatus = 7;
        return 0;
    }

    if (GetVariantsSize(pTag))
        bPosixVariant = 1;

    n = GetExtensionsSize(pTag);
    for (i = 0; i < n; i++)
    {
        pszKey = GetExtensionKey(pTag, i);
        pszValue = GetExtensionValue(pTag, i);
        if (*pszKey == 'u')
        {
            sub_00000001413A7E90(pszValue, &pFirst, pBuffer, nBufferSize, &bPosixVariant, pStatus);
            if (*pStatus > 0)
                break;
        }
        else
        {
            pKeyword = (ExtensionEntry*)Allocate(sizeof(ExtensionEntry));
            if (pKeyword == nullptr)
            {
                *pStatus = 7;
                break;
            }
            pKeyword->pszKey = pszKey;
            pKeyword->pszValue = pszValue;
            if (!AddExtension(&pFirst, pKeyword))
            {
                Free(pKeyword);
                *pStatus = 1;
                break;
            }
        }
    }

    if (*pStatus <= 0)
    {
        pszValue = pTag->pszPrivateUse;
        if ((int)strlen(pszValue) > 0)
        {
            pKeyword = (ExtensionEntry*)Allocate(sizeof(ExtensionEntry));
            if (pKeyword == nullptr)
            {
                *pStatus = 7;
            }
            else
            {
                pKeyword->pszKey = g_000000014161ED54;
                pKeyword->pszValue = pszValue;
                if (!AddExtension(&pFirst, pKeyword))
                {
                    Free(pKeyword);
                    *pStatus = 1;
                }
            }
        }
    }

    if (*pStatus <= 0 && bPosixVariant)
    {
        nLength = (int)strlen("_POSIX");
        if (nResult < nCapacity)
            memcpy(pszAppendAt + nResult, "_POSIX", Min(nLength, nCapacity - nResult));
        nResult += nLength;
    }

    if (*pStatus <= 0 && pFirst != nullptr)
    {
        signed char bFirstValue = 1;
        pKeyword = pFirst;
        do
        {
            if (nResult < nCapacity)
            {
                if (bFirstValue)
                {
                    *(pszAppendAt + nResult) = '@';
                    bFirstValue = 0;
                }
                else
                {
                    *(pszAppendAt + nResult) = ';';
                }
            }
            nResult++;

            nLength = (int)strlen(pKeyword->pszKey);
            if (nResult < nCapacity)
                memcpy(pszAppendAt + nResult, pKeyword->pszKey, Min(nLength, nCapacity - nResult));
            nResult += nLength;

            if (nResult < nCapacity)
                *(pszAppendAt + nResult) = '=';
            nResult++;

            nLength = (int)strlen(pKeyword->pszValue);
            if (nResult < nCapacity)
                memcpy(pszAppendAt + nResult, pKeyword->pszValue, Min(nLength, nCapacity - nResult));
            nResult += nLength;

            pKeyword = pKeyword->pNext;
        } while (pKeyword);
    }

    pKeyword = pFirst;
    while (pKeyword != nullptr)
    {
        ExtensionEntry* pNext = pKeyword->pNext;
        Free(pKeyword);
        pKeyword = pNext;
    }

    Free(pBuffer);

    if (*pStatus > 0)
        return 0;

    return TerminateChars(pszAppendAt, nCapacity, nResult, pStatus);
}
