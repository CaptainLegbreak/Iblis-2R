#include <string.h>

typedef void (*Free_0000000140614050)(void*, int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the default free function takes the memory and flags of the free hook, as 496 matched units declare it
extern "C" long _InterlockedIncrement(long volatile*);
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

struct Text_140811830
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
    int nUnknown0C;                         // 0x0C
    int nFlags;                             // 0x10
    int nUnknown14[3];                      // 0x14
    union
    {
        char szLocal[8];                    // 0x20
        const char* pExternal;
    };
    const char* Data() const { return nFlags < 0 ? pExternal : szLocal; }
};

Text_140811830** sub_00000001407E4980(Text_140811830** pString, const char* pText, int nLength);   // 0x00000001407E4980
// iblis: differs returns the address of the text pointer it fills; the callers read it from rax

// Drops one reference and frees the text when it was the last one.
inline void Release(Text_140811830* pText)
{
    if (pText && _InterlockedExchangeAdd(&pText->nRefs, -1) == 1)
    {
        pText->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pText, 0);
        else
            sub_00000001407E3030(pText, 0);
    }
}

struct Index_140811830
{
    unsigned int nValue;                    // 0x00
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is a one-member class; the compiler reads it again at every compare
extern const unsigned short g_0000000141DE7530[256];   // 0x0000000141DE7530

struct Value_140811830
{
    int n[4];                               // 0x00
    bool operator==(const Value_140811830& tOther) const
    {
        for (unsigned int i = 0; i < 4; ++i)
        {
            if (n[i] != tOther.n[i])
                return false;
        }
        return true;
    }
};

struct Entry_140811830
{
    const char* szName;                     // 0x00
    Value_140811830 tValue;                 // 0x08
};

struct Enum_140811830
{
    const Entry_140811830* pEntries;        // 0x00
    unsigned int nCount;                    // 0x08

    Index_140811830 FindName(const char* pText, unsigned int nLength) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const Entry_140811830& e = pEntries[i];
            if (!strncmp(e.szName, pText, nLength))
                return Index_140811830{ i };
        }
        return (*(Index_140811830*)&g_0000000141D38140);
    }
    Index_140811830 FindValue(const Value_140811830& tValue) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const Value_140811830& e = pEntries[i].tValue;
            if (e == tValue)
                return Index_140811830{ i };
        }
        return (*(Index_140811830*)&g_0000000141D38140);
    }
};

const char* sub_000000014080C0B0(int* pResult, const char* szBegin, const char* szEnd);   // 0x000000014080C0B0
// iblis: differs returns where the number ended, passed on from 0x1407F4750; the callers read it from rax
int sub_0000000140817CF0(const char* pText, unsigned int nLength, const char* szName, unsigned int* pFlags);   // 0x0000000140817CF0
void sub_0000000140806260(unsigned int* pFlags, void* p2, ...);   // 0x0000000140806260
void sub_0000000140806280(unsigned int* pFlags, void* p2, ...);   // 0x0000000140806280

// Reads numbers separated by commas. Returns where it stopped, or null after clearing the value.
inline const char* ReadNumbers(Value_140811830* pValue, const char* pText, const char* pEnd)
{
    const char* pStop = sub_000000014080C0B0(&pValue->n[0], pText, pEnd);
    if (!pStop)
        goto L_fail;
    {
        unsigned int i = 1;
        do
        {
            if (pStop >= pEnd - 1 || *pStop != ',')
                goto L_fail;
            pStop = sub_000000014080C0B0(&pValue->n[i], pStop + 1, pEnd);
            if (!pStop)
                goto L_fail;
            ++i;
        } while (i < 4);
    }
    return pStop;

L_fail:
    for (unsigned int i = 0; i < 4; ++i)
        pValue->n[i] = 0;
    return nullptr;
}

inline int ReadValue(const char* pText, unsigned int nLength, Value_140811830* pValue, Value_140811830* pLocal, const Enum_140811830* pEnum, unsigned int* pFlags)
{
    const unsigned int nPrefix = sizeof("uint4(") - 1;
    if (strncmp(pText, "uint4(", nLength >= nPrefix ? nPrefix : nLength))
    {
        sub_0000000140806260(pFlags, (void*)"unexpected expression: \"%s\", expecting [%s];", pText, "uint4(");
        return 0;
    }
    const char* pStart = pText + nPrefix;
    const char* pStop = ReadNumbers(pEnum ? pLocal : pValue, pStart, pStart + nLength);
    if (pStop && *pStop == ')')
        return (int)(pStop - pText + 1);
    return (unsigned int)sub_0000000140817CF0(pText, nLength, "uint4(", pFlags);
}

// Reads a named value of an enumeration or a "uint4(..)" expression. Returns the number of characters read, 0 on an error.
// 0x0000000140811830
unsigned int sub_0000000140811830(const char* pText, unsigned int nLength, void*, unsigned int* pFlags, Value_140811830* pValue, const Enum_140811830* pEnum)
{
    if (pEnum)
    {
        unsigned int nName = 0;
        for (unsigned char c = pText[0]; c && (g_0000000141DE7530[c] & 0x880); c = pText[nName])
            ++nName;
        Index_140811830 tIndex = pEnum->FindName(pText, nName);
        if (tIndex.nValue != (*(Index_140811830*)&g_0000000141D38140).nValue)
        {
            *pValue = pEnum->pEntries[tIndex.nValue].tValue;
            if (nName)
                return nName;
        }
    }

    Text_140811830* pNewName;
    Value_140811830 tValue;
    const unsigned int nRead = (unsigned int)ReadValue(pText, nLength, pValue, &tValue, pEnum, pFlags);
    if (pEnum)
    {
        Text_140811830* pName = nullptr;
        if (nRead)
        {
            Index_140811830 tIndex = pEnum->FindValue(tValue);
            if (tIndex.nValue != (*(Index_140811830*)&g_0000000141D38140).nValue)
            {
                *pValue = tValue;
                return nRead;
            }
            pName = *sub_00000001407E4980(&pNewName, pText, nRead);
            if (pName)
                _InterlockedIncrement(&pName->nRefs);
            Release(pNewName);
        }
        sub_0000000140806280(pFlags, (void*)"Text loader: Unexpected enum value: \"%s\"", pName ? pName->Data() : nullptr);
        Release(pName);
        return 0;
    }
    return nRead;
}
