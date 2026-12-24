
#include <string.h>

typedef void (*Free_00000001405A5060)(void*, int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the default free function takes the memory and flags of the free hook, as 496 matched units declare it
extern "C" long _InterlockedIncrement(long volatile*);
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

struct Text_14079F190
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

Text_14079F190** sub_0000000140773860(Text_14079F190** pString, const char* pText, int nLength);   // 0x0000000140773860
// iblis: differs returns the address of the text pointer it fills; the callers read it from rax

// Drops one reference and frees the text when it was the last one.
inline void Release(Text_14079F190* pText)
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

struct Index_14079F190
{
    unsigned int nValue;                    // 0x00
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern const unsigned short g_0000000141CF8320[256];   // 0x0000000141CF8320

struct Value_14079F190
{
    bool b[3];                              // 0x00
    bool operator==(const Value_14079F190& tOther) const
    {
        for (unsigned int i = 0; i < 3; ++i)
        {
            if (b[i] != tOther.b[i])
                return false;
        }
        return true;
    }
};

struct Entry_14079F190
{
    const char* szName;                     // 0x00
    Value_14079F190 tValue;                 // 0x08
};

struct Enum_14079F190
{
    const Entry_14079F190* pEntries;        // 0x00
    unsigned int nCount;                    // 0x08

    Index_14079F190 FindName(const char* pText, unsigned int nLength) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const char* const szName = pEntries[i].szName;
            if (!strncmp(szName, pText, nLength))
                return Index_14079F190{ i };
        }
        return (*(Index_14079F190*)&g_0000000141C48F60);
    }
    Index_14079F190 FindValue(const Value_14079F190& tValue) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const Value_14079F190& e = pEntries[i].tValue;
            if (e == tValue)
                return Index_14079F190{ i };
        }
        return (*(Index_14079F190*)&g_0000000141C48F60);
    }
};

unsigned int sub_00000001407A6D80(const char* pText, unsigned int nLength, bool* pValues, unsigned int nCount, const char* szName, void*, unsigned int* pFlags);   // 0x00000001407A6D80
void sub_0000000140795160(unsigned int* pFlags, void* p2, ...);   // 0x0000000140795160

// non-original: the third argument, which nobody reads, and the value read from the text share the argument's home slot.
union Slot_14079F190
{
    int nUnread;
    Value_14079F190 tValue;
};

// Reads a named value of an enumeration or a "bool3(..)" expression. Returns the number of characters read, 0 on an error.
// 0x000000014079F190
unsigned int sub_000000014079F190(const char* pText, unsigned int nLength, Slot_14079F190 tSlot, unsigned int* pFlags, Value_14079F190* pValue, const Enum_14079F190* pEnum)
{
    // non-original: `> nullptr` keeps the later tests of pEnum, which the link-time build left in place.
    if (pEnum > nullptr)
    {
        unsigned int nName = 0;
        for (unsigned char c = pText[0]; c && (g_0000000141CF8320[c] & 0x880); c = pText[nName])
            ++nName;
        Index_14079F190 tIndex = pEnum->FindName(pText, nName);
        if (tIndex.nValue != (*(Index_14079F190*)&g_0000000141C48F60).nValue)
        {
            *pValue = pEnum->pEntries[tIndex.nValue].tValue;
            if (nName)
                return nName;
        }
    }

    // non-original: the alignment keeps the text in the frame, where the original has it, and not in an argument's home slot.
    alignas(16) Text_14079F190* pNewName;
    Value_14079F190& tValue = tSlot.tValue;
    const unsigned int nRead = sub_00000001407A6D80(pText, nLength, pEnum ? tValue.b : pValue->b, 3, "bool3(", nullptr, pFlags);
    if (pEnum)
    {
        Text_14079F190* pName = nullptr;
        if (nRead)
        {
            Index_14079F190 tIndex = pEnum->FindValue(tValue);
            if (tIndex.nValue != (*(Index_14079F190*)&g_0000000141C48F60).nValue)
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
