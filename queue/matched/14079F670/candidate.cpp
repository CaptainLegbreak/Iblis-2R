#include <string.h>

typedef void (*Free_00000001405A5060)(void*, int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the default free function takes the memory and flags of the free hook, as 496 matched units declare it
extern "C" long _InterlockedIncrement(long volatile*);
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

struct Text_14079F670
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

Text_14079F670** sub_0000000140773860(Text_14079F670** pString, const char* pText, int nLength);   // 0x0000000140773860
// iblis: differs returns the address of the text pointer it fills; the callers read it from rax

// Drops one reference and frees the text when it was the last one.
inline void Release(Text_14079F670* pText)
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

struct Index_14079F670
{
    unsigned int nValue;                    // 0x00
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern const unsigned short g_0000000141CF8320[256];   // 0x0000000141CF8320

struct Entry_14079F670
{
    const char* szName;                     // 0x00
    int tValue;                 // 0x08
};

struct Enum_14079F670
{
    const Entry_14079F670* pEntries;        // 0x00
    unsigned int nCount;                    // 0x08

    Index_14079F670 FindName(const char* pText, unsigned int nLength) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const char* szName = pEntries[i].szName;
            if (!strncmp(szName, pText, nLength))
                return Index_14079F670{ i };
        }
        return (*(Index_14079F670*)&g_0000000141C48F60);
    }
    Index_14079F670 FindValue(const int& tValue) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const int& e = pEntries[i].tValue;
            if (e == tValue)
                return Index_14079F670{ i };
        }
        return (*(Index_14079F670*)&g_0000000141C48F60);
    }
};

struct Result_14079AF90
{
    int nCode;                              // 0x00
};

const char* sub_000000014078D750(Result_14079AF90* pResult, const char* szBegin, const char* szEnd);   // 0x000000014078D750
void sub_000000014079B080(unsigned int* pFlags, const char* szText);   // 0x000000014079B080
void sub_0000000140795160(unsigned int* pFlags, void* p2, ...);   // 0x0000000140795160

inline unsigned int ReadValue(const char* pText, unsigned int nLength, int* pValue, unsigned int* pFlags)
{
    const char* pStop = sub_000000014078D750((Result_14079AF90*)pValue, pText, pText + nLength);
    if (pStop)
        return (unsigned int)(pStop - pText);
    sub_000000014079B080(pFlags, pText);
    return 0;
}

// Reads a named value of an enumeration or a intean. Returns the number of characters read, 0 on an error.
// 0x000000014079F670
unsigned int sub_000000014079F670(const char* pText, unsigned int nLength, unsigned int nType, unsigned int* pFlags, int* pValue, const Enum_14079F670* pEnum)
{
    nType = 1;                              // the linker folded this argument to a constant; only its home store is left
    if (nType != 1)
        return 0;

    if (pEnum)
    {
        unsigned int nName = 0;
        for (unsigned char c = pText[0]; c && (g_0000000141CF8320[c] & 0x880); c = pText[nName])
            ++nName;
        Index_14079F670 tIndex = pEnum->FindName(pText, nName);
        if (tIndex.nValue != (*(Index_14079F670*)&g_0000000141C48F60).nValue)
        {
            *pValue = pEnum->pEntries[tIndex.nValue].tValue;
            if (nName)
                return nName;
        }
    }

    Text_14079F670* pNewName;
    int tValue;
    const unsigned int nRead = ReadValue(pText, nLength, pEnum ? &tValue : pValue, pFlags);
    if (pEnum)
    {
        Text_14079F670* pName = nullptr;
        if (nRead)
        {
            Index_14079F670 tIndex = pEnum->FindValue(tValue);
            if (tIndex.nValue != (*(Index_14079F670*)&g_0000000141C48F60).nValue)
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
