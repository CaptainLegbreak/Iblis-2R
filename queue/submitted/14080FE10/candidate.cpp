#include <string.h>

typedef void (*Free_0000000140614050)(void*, int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the default free function takes the memory and flags of the free hook, as 496 matched units declare it
extern "C" long _InterlockedIncrement(long volatile*);
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

struct Text_14080FE10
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

Text_14080FE10** sub_00000001407E4980(Text_14080FE10** pString, const char* pText, int nLength);   // 0x00000001407E4980
// iblis: differs returns the address of the text pointer it fills; the callers read it from rax

// Drops one reference and frees the text when it was the last one.
inline void Release(Text_14080FE10* pText)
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

struct Index_14080FE10
{
    unsigned int nValue;                    // 0x00
};
extern int g_0000000141D38140;   // 0x0000000141D38140
extern const unsigned short g_0000000141DE7530[256];   // 0x0000000141DE7530

struct Entry_14080FE10
{
    const char* szName;                     // 0x00
    bool tValue;                            // 0x08
};

struct Enum_14080FE10
{
    const Entry_14080FE10* pEntries;        // 0x00
    unsigned int nCount;                    // 0x08

    Index_14080FE10 FindName(const char* pText, unsigned int nLength) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const char* szName = pEntries[i].szName;
            if (!strncmp(szName, pText, nLength))
                return Index_14080FE10{ i };
        }
        return (*(Index_14080FE10*)&g_0000000141D38140);
    }
    Index_14080FE10 FindValue(const bool& tValue) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const bool& e = pEntries[i].tValue;
            if (e == tValue)
                return Index_14080FE10{ i };
        }
        return (*(Index_14080FE10*)&g_0000000141D38140);
    }
};

int sub_0000000140817BB0(const char* szText, unsigned int nLength, bool* pValue, unsigned int* pFlags);   // 0x0000000140817BB0
void sub_0000000140806280(unsigned int* pFlags, void* p2, ...);   // 0x0000000140806280

// Finds the name the text starts with and writes its value. Returns the length of the name, 0 when there is none.
inline unsigned int ReadName(const Enum_14080FE10* pEnum, const char* pText, bool& tValue)
{
    unsigned int nName = 0;
    for (unsigned char c = pText[0]; c && (g_0000000141DE7530[c] & 0x880); c = pText[nName])
        ++nName;
    Index_14080FE10 tIndex = pEnum->FindName(pText, nName);
    if (tIndex.nValue == (*(Index_14080FE10*)&g_0000000141D38140).nValue)
        return 0;
    tValue = pEnum->pEntries[tIndex.nValue].tValue;
    return nName;
}

// Reads a named value of an enumeration or a bool. Returns the number of characters read, 0 on an error.
// 0x000000014080FE10
unsigned int sub_000000014080FE10(const char* pText, unsigned int nLength, unsigned int nType, unsigned int* pFlags, bool* pValue, const Enum_14080FE10* pEnum)
{
    nType = 1;                              // the linker folded this argument to a constant; only its home store is left
    if (nType != 1)
        return 0;

    if (pEnum)
    {
        const unsigned int nName = ReadName(pEnum, pText, *pValue);
        if (nName)
            return nName;
    }

    Text_14080FE10* pNewName;
    bool tValue;
    const unsigned int nRead = sub_0000000140817BB0(pText, nLength, pEnum ? &tValue : pValue, pFlags);
    if (pEnum)
    {
        Text_14080FE10* pName = nullptr;
        if (nRead)
        {
            Index_14080FE10 tIndex = pEnum->FindValue(tValue);
            if (tIndex.nValue != (*(Index_14080FE10*)&g_0000000141D38140).nValue)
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
