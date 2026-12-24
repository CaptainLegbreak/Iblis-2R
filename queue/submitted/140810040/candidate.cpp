
#include <string.h>

typedef void (*Free_0000000140614050)(void*, int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the default free function takes the memory and flags of the free hook, as 496 matched units declare it
extern "C" long _InterlockedIncrement(long volatile*);
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

struct Text_140810040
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

Text_140810040** sub_00000001407E4980(Text_140810040** pString, const char* pText, int nLength);   // 0x00000001407E4980
// iblis: differs returns the address of the text pointer it fills; the callers read it from rax

// Drops one reference and frees the text when it was the last one.
inline void Release(Text_140810040* pText)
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

struct Index_140810040
{
    unsigned int nValue;                    // 0x00
};
extern int g_0000000141D38140;   // 0x0000000141D38140
extern const unsigned short g_0000000141DE7530[256];   // 0x0000000141DE7530

struct Value_140810040
{
    bool b[2];                              // 0x00
    bool operator==(const Value_140810040& tOther) const
    {
        for (unsigned int i = 0; i < 2; ++i)
        {
            if (b[i] != tOther.b[i])
                return false;
        }
        return true;
    }
};

struct Entry_140810040
{
    const char* szName;                     // 0x00
    Value_140810040 tValue;                 // 0x08
};

struct Enum_140810040
{
    const Entry_140810040* pEntries;        // 0x00
    unsigned int nCount;                    // 0x08

    Index_140810040 FindName(const char* pText, unsigned int nLength) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const char* const szName = pEntries[i].szName;
            if (!strncmp(szName, pText, nLength))
                return Index_140810040{ i };
        }
        return (*(Index_140810040*)&g_0000000141D38140);
    }
    Index_140810040 FindValue(const Value_140810040& tValue) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const Value_140810040& e = pEntries[i].tValue;
            if (e == tValue)
                return Index_140810040{ i };
        }
        return (*(Index_140810040*)&g_0000000141D38140);
    }
};

unsigned int sub_0000000140817EA0(const char* pText, unsigned int nLength, bool* pValues, unsigned int nCount, const char* szName, void*, unsigned int* pFlags);   // 0x0000000140817EA0
void sub_0000000140806280(unsigned int* pFlags, void* p2, ...);   // 0x0000000140806280

// non-original: the third argument, which nobody reads, and the value read from the text share the argument's home slot.
union Slot_140810040
{
    int nUnread;
    Value_140810040 tValue;
};

// Reads a named value of an enumeration or a "bool2(..)" expression. Returns the number of characters read, 0 on an error.
// 0x0000000140810040
unsigned int sub_0000000140810040(const char* pText, unsigned int nLength, Slot_140810040 tSlot, unsigned int* pFlags, Value_140810040* pValue, const Enum_140810040* pEnum)
{
    // non-original: `> nullptr` keeps the later tests of pEnum, which the link-time build left in place.
    if (pEnum > nullptr)
    {
        unsigned int nName = 0;
        for (unsigned char c = pText[0]; c && (g_0000000141DE7530[c] & 0x880); c = pText[nName])
            ++nName;
        Index_140810040 tIndex = pEnum->FindName(pText, nName);
        if (tIndex.nValue != (*(Index_140810040*)&g_0000000141D38140).nValue)
        {
            *pValue = pEnum->pEntries[tIndex.nValue].tValue;
            if (nName)
                return nName;
        }
    }

    // non-original: the alignment keeps the text in the frame, where the original has it, and not in an argument's home slot.
    alignas(16) Text_140810040* pNewName;
    Value_140810040& tValue = tSlot.tValue;
    const unsigned int nRead = sub_0000000140817EA0(pText, nLength, pEnum ? tValue.b : pValue->b, 2, "bool2(", nullptr, pFlags);
    if (pEnum)
    {
        Text_140810040* pName = nullptr;
        if (nRead)
        {
            Index_140810040 tIndex = pEnum->FindValue(tValue);
            if (tIndex.nValue != (*(Index_140810040*)&g_0000000141D38140).nValue)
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
