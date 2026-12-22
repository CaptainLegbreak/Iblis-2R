// Formats "{index:options}" fields with one formatter per argument, "{{" for a brace. Writes at most nCapacity bytes and
// returns the length the whole text needs.
#include <string.h>

struct Argument_140BD19A0
{
    const void* pValue;                     // 0x00
    unsigned long long (*pfnFormat)(char* pTo, unsigned long long nCapacity, const void* pValue, const char* pOptions);   // 0x08
};

inline unsigned long long LengthUpTo_140BD19A0(const char* pText, const char* pEnd)
{
    const char* p = pText;
    while (p < pEnd && *p)
        ++p;
    return p - pText;
}

inline unsigned long long Copy_140BD19A0(char* pTo, unsigned long long nCapacity, const char* pFrom, const char* pEnd)
{
    unsigned long long nLength = LengthUpTo_140BD19A0(pFrom, pEnd);
    if (nCapacity)
    {
        --nCapacity;
        unsigned long long nCopy = nLength < nCapacity ? nLength : nCapacity;
        memcpy(pTo, pFrom, nCopy);
        pTo[nCopy] = 0;
    }
    return nLength;
}

inline unsigned long long Room_140BD19A0(unsigned long long nCapacity, unsigned long long nUsed)
{
    return nCapacity > nUsed ? nCapacity - nUsed : 0;
}

// 0x0000000140BD19A0
unsigned long long sub_0000000140BD19A0(char* pTo, unsigned long long nCapacity, const char* pFormat, const Argument_140BD19A0* pArguments, unsigned long long nArguments)
{
    unsigned long long nUsed = 0;
    unsigned int nIndex = 0;
    const char* p = pFormat;
    if (*pFormat)
    {
        for (;;)
        {
            while (*p != '{' && *p)
                ++p;
            nUsed += Copy_140BD19A0(pTo + nUsed, Room_140BD19A0(nCapacity, nUsed), pFormat, p);
            if (!*p)
                break;
            pFormat = p;
            ++p;
            const char* pField = p;
            char c = *p;
            if (c == '{')
            {
                pFormat = p;
                goto Step;
            }
            if (c != '}')
            {
                if ((unsigned char)(c - '0') > 10)
                {
                    goto Next;
                }
                char d = c;
                do
                {
                    if (!d)
                        goto Next;
                    d = *++p;
                } while (d != '}');
            }
            {
                unsigned int nParsed = 0;
                while (c >= '0' && c <= '9')
                {
                    nParsed = nParsed * 10 + c - '0';
                    nIndex = nParsed;
                    c = *++pField;
                }
            }
            if (nIndex >= nArguments)
            {
                ++p;
                goto Next;
            }
            {
                if (*pField == ':')
                    ++pField;
                if (p - pField >= 256)
                {
                    ++p;
                    goto Next;
                }
                {
                    char aOptions[256];
                    Copy_140BD19A0(aOptions, sizeof(aOptions), pField, p);
                    const Argument_140BD19A0& tArgument = pArguments[nIndex];
                    ++nIndex;
                    unsigned long long (*pfnFormat)(char*, unsigned long long, const void*, const char*) = tArgument.pfnFormat;
                    nUsed += pfnFormat(pTo + nUsed, Room_140BD19A0(nCapacity, nUsed), tArgument.pValue, aOptions);
                    pFormat = p + 1;
                }
            }
        Step:
            ++p;
        Next:;
            if (!*pFormat)
                break;
        }
    }
    return nUsed;
}
