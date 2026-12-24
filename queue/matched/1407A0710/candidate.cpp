#include <string.h>

typedef void (*Free_00000001405A5060)(void*, int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the default free function takes the memory and flags of the free hook, as 496 matched units declare it
extern "C" long _InterlockedIncrement(long volatile*);
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

struct Text_1407A0710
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

Text_1407A0710** sub_0000000140773860(Text_1407A0710** pString, const char* pText, int nLength);   // 0x0000000140773860
// iblis: differs returns the address of the text pointer it fills; the callers read it from rax

// Drops one reference and frees the text when it was the last one.
inline void Release(Text_1407A0710* pText)
{
    if (pText && _InterlockedExchangeAdd(&pText->nRefs, -1) == 1)
    {
        pText->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pText, 0);
        else
            sub_0000000140771F10(pText, 0);
    }
}

struct Index_1407A0710
{
    unsigned int nValue;                    // 0x00
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern const unsigned short g_0000000141CF8320[256];   // 0x0000000141CF8320

struct Value_1407A0710
{
    int n[4];                               // 0x00
    bool operator==(const Value_1407A0710& tOther) const
    {
        for (unsigned int i = 0; i < 4; ++i)
        {
            if (n[i] != tOther.n[i])
                return false;
        }
        return true;
    }
};

struct Entry_1407A0710
{
    const char* szName;                     // 0x00
    Value_1407A0710 tValue;                 // 0x08
};

struct Enum_1407A0710
{
    const Entry_1407A0710* pEntries;        // 0x00
    unsigned int nCount;                    // 0x08

    Index_1407A0710 FindName(const char* pText, unsigned int nLength) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const Entry_1407A0710& e = pEntries[i];
            if (!strncmp(e.szName, pText, nLength))
                return Index_1407A0710{ i };
        }
        return (*(Index_1407A0710*)&g_0000000141C48F60);
    }
    Index_1407A0710 FindValue(const Value_1407A0710& tValue) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const Value_1407A0710& e = pEntries[i].tValue;
            if (e == tValue)
                return Index_1407A0710{ i };
        }
        return (*(Index_1407A0710*)&g_0000000141C48F60);
    }
};

const char* sub_000000014079AF90(int* pResult, const char* szBegin, const char* szEnd);   // 0x000000014079AF90
// iblis: differs returns where the number ended, passed on from 0x140783630; the callers read it from rax
int sub_00000001407A6BD0(const char* pText, unsigned int nLength, const char* szName, unsigned int* pFlags);   // 0x00000001407A6BD0
void sub_0000000140795140(unsigned int* pFlags, void* p2, ...);   // 0x0000000140795140
void sub_0000000140795160(unsigned int* pFlags, void* p2, ...);   // 0x0000000140795160

// Reads numbers separated by commas. Returns where it stopped, or null after clearing the value.
inline const char* ReadNumbers(Value_1407A0710* pValue, const char* pText, const char* pEnd)
{
    const char* pStop = sub_000000014079AF90(&pValue->n[0], pText, pEnd);
    if (!pStop)
        goto L_fail;
    {
        unsigned int i = 1;
        do
        {
            if (pStop >= pEnd - 1 || *pStop != ',')
                goto L_fail;
            pStop = sub_000000014079AF90(&pValue->n[i], pStop + 1, pEnd);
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

inline int ReadValue(const char* pText, unsigned int nLength, Value_1407A0710* pValue, Value_1407A0710* pLocal, const Enum_1407A0710* pEnum, unsigned int* pFlags)
{
    const unsigned int nPrefix = sizeof("uint4(") - 1;
    if (strncmp(pText, "uint4(", nLength >= nPrefix ? nPrefix : nLength))
    {
        sub_0000000140795140(pFlags, (void*)"unexpected expression: \"%s\", expecting [%s];", pText, "uint4(");
        return 0;
    }
    const char* pStart = pText + nPrefix;
    const char* pStop = ReadNumbers(pEnum ? pLocal : pValue, pStart, pStart + nLength);
    if (pStop && *pStop == ')')
        return (int)(pStop - pText + 1);
    return (unsigned int)sub_00000001407A6BD0(pText, nLength, "uint4(", pFlags);
}

// Reads a named value of an enumeration or a "uint4(..)" expression. Returns the number of characters read, 0 on an error.
// 0x00000001407A0710
unsigned int sub_00000001407A0710(const char* pText, unsigned int nLength, void*, unsigned int* pFlags, Value_1407A0710* pValue, const Enum_1407A0710* pEnum)
{
    if (pEnum)
    {
        unsigned int nName = 0;
        for (unsigned char c = pText[0]; c && (g_0000000141CF8320[c] & 0x880); c = pText[nName])
            ++nName;
        Index_1407A0710 tIndex = pEnum->FindName(pText, nName);
        if (tIndex.nValue != (*(Index_1407A0710*)&g_0000000141C48F60).nValue)
        {
            *pValue = pEnum->pEntries[tIndex.nValue].tValue;
            if (nName)
                return nName;
        }
    }

    Text_1407A0710* pNewName;
    Value_1407A0710 tValue;
    const unsigned int nRead = (unsigned int)ReadValue(pText, nLength, pValue, &tValue, pEnum, pFlags);
    if (pEnum)
    {
        Text_1407A0710* pName = nullptr;
        if (nRead)
        {
            Index_1407A0710 tIndex = pEnum->FindValue(tValue);
            if (tIndex.nValue != (*(Index_1407A0710*)&g_0000000141C48F60).nValue)
            {
                *pValue = tValue;
                return nRead;
            }
            pName = *sub_0000000140773860(&pNewName, pText, nRead);
            if (pName)
                _InterlockedIncrement(&pName->nRefs);
            Release(pNewName);
        }
        sub_0000000140795160(pFlags, (void*)"Text loader: Unexpected enum value: \"%s\"", pName ? pName->Data() : nullptr);
        Release(pName);
        return 0;
    }
    return nRead;
}
