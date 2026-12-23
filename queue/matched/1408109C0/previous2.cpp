#include <string.h>

typedef void (*Free_0000000140614050)(void*, int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the default free function takes the memory and flags of the free hook, as 496 matched units declare it
extern "C" long _InterlockedIncrement(long volatile*);
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

struct Text_1408109C0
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

Text_1408109C0** sub_00000001407E4980(Text_1408109C0** pString, const char* pText, int nLength);   // 0x00000001407E4980
// iblis: differs returns the address of the text pointer it fills; the callers read it from rax

// Drops one reference and frees the text when it was the last one.
inline void Release(Text_1408109C0* pText)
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

struct Index_1408109C0
{
    unsigned int nValue;                    // 0x00
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is a one-member class; the compiler reads it again at every compare
extern const unsigned short g_0000000141DE7530[256];   // 0x0000000141DE7530

struct Entry_1408109C0
{
    const char* szName;                     // 0x00
    unsigned int tValue;                 // 0x08
};

struct Enum_1408109C0
{
    const Entry_1408109C0* pEntries;        // 0x00
    unsigned int nCount;                    // 0x08

    Index_1408109C0 FindName(const char* pText, unsigned int nLength) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const char* szName = pEntries[i].szName;
            if (!strncmp(szName, pText, nLength))
                return Index_1408109C0{ i };
        }
        return (*(Index_1408109C0*)&g_0000000141D38140);
    }
    Index_1408109C0 FindValue(const unsigned int& tValue) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const unsigned int& e = pEntries[i].tValue;
            if (e == tValue)
                return Index_1408109C0{ i };
        }
        return (*(Index_1408109C0*)&g_0000000141D38140);
    }
};

struct Result_14080C0B0
{
    int nCode;                              // 0x00
};

const char* sub_000000014080C0B0(Result_14080C0B0* pResult, const char* szBegin, const char* szEnd);   // 0x000000014080C0B0
// iblis: differs returns where the number ended, passed on from 0x1407F4750; the callers read it from rax
void sub_000000014080C130(unsigned int* pFlags, const char* szText);   // 0x000000014080C130
void sub_0000000140806280(unsigned int* pFlags, void* p2, ...);   // 0x0000000140806280

inline unsigned int ReadValue(const char* pText, unsigned int nLength, unsigned int* pValue, unsigned int* pFlags)
{
    const char* pStop = sub_000000014080C0B0((Result_14080C0B0*)pValue, pText, pText + nLength);
    if (pStop)
        return (unsigned int)(pStop - pText);
    sub_000000014080C130(pFlags, pText);
    return 0;
}

// Reads a named value of an enumeration or a unsigned intean. Returns the number of characters read, 0 on an error.
// 0x00000001408109C0
unsigned int sub_00000001408109C0(const char* pText, unsigned int nLength, unsigned int nType, unsigned int* pFlags, unsigned int* pValue, const Enum_1408109C0* pEnum)
{
    nType = 1;                              // the linker folded this argument to a constant; only its home store is left
    if (nType != 1)
        return 0;

    if (pEnum)
    {
        unsigned int nName = 0;
        for (unsigned char c = pText[0]; c && (g_0000000141DE7530[c] & 0x880); c = pText[nName])
            ++nName;
        Index_1408109C0 tIndex = pEnum->FindName(pText, nName);
        if (tIndex.nValue != (*(Index_1408109C0*)&g_0000000141D38140).nValue)
        {
            *pValue = pEnum->pEntries[tIndex.nValue].tValue;
            if (nName)
                return nName;
        }
    }

    Text_1408109C0* pNewName;
    unsigned int tValue;
    const unsigned int nRead = ReadValue(pText, nLength, pEnum ? &tValue : pValue, pFlags);
    if (pEnum)
    {
        Text_1408109C0* pName = nullptr;
        if (nRead)
        {
            Index_1408109C0 tIndex = pEnum->FindValue(tValue);
            if (tIndex.nValue != (*(Index_1408109C0*)&g_0000000141D38140).nValue)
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
