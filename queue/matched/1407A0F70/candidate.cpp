// iblis: fp:fast

#include <string.h>

typedef void (*Free_00000001405A5060)(void*, int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the default free function takes the memory and flags of the free hook, as 496 matched units declare it
extern "C" long _InterlockedIncrement(long volatile*);
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

struct Text_1407A0F70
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

Text_1407A0F70** sub_0000000140773860(Text_1407A0F70** pString, const char* pText, int nLength);   // 0x0000000140773860
// iblis: differs returns the address of the text pointer it fills; the callers read it from rax

// Drops one reference and frees the text when it was the last one.
inline void Release(Text_1407A0F70* pText)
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

struct Index_1407A0F70
{
    unsigned int nValue;                    // 0x00
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern const unsigned short g_0000000141CF8320[256];   // 0x0000000141CF8320

struct Value_1407A0F70
{
    float f[2];                             // 0x00
    bool operator==(const Value_1407A0F70& tOther) const
    {
        for (unsigned int i = 0; i < 2; ++i)
        {
            if (f[i] != tOther.f[i])
                return false;
        }
        return true;
    }
};

struct Entry_1407A0F70
{
    const char* szName;                     // 0x00
    Value_1407A0F70 tValue;                 // 0x08
};

struct Enum_1407A0F70
{
    const Entry_1407A0F70* pEntries;        // 0x00
    unsigned int nCount;                    // 0x08

    Index_1407A0F70 FindName(const char* pText, unsigned int nLength) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const char* const szName = pEntries[i].szName;
            if (!strncmp(szName, pText, nLength))
                return Index_1407A0F70{ i };
        }
        return (*(Index_1407A0F70*)&g_0000000141C48F60);
    }
    Index_1407A0F70 FindValue(const Value_1407A0F70& tValue) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const Value_1407A0F70& e = pEntries[i].tValue;
            if (e == tValue)
                return Index_1407A0F70{ i };
        }
        return (*(Index_1407A0F70*)&g_0000000141C48F60);
    }
};

unsigned int sub_00000001407A6C60(const char* pText, unsigned int nLength, float* pValues, unsigned int nCount, const char* szName, void*, unsigned int* pFlags);   // 0x00000001407A6C60
void sub_0000000140795160(unsigned int* pFlags, void* p2, ...);   // 0x0000000140795160

// Reads a named value of an enumeration or a "float2(..)" expression. Returns the number of characters read, 0 on an error.
// 0x00000001407A0F70
unsigned int sub_00000001407A0F70(const char* pText, unsigned int nLength, void*, unsigned int* pFlags, Value_1407A0F70* pValue, const Enum_1407A0F70* pEnum)
{
    // non-original: `> nullptr` keeps the later tests of pEnum, which the link-time build left in place.
    if (pEnum > nullptr)
    {
        unsigned int nName = 0;
        for (unsigned char c = pText[0]; c && (g_0000000141CF8320[c] & 0x880); c = pText[nName])
            ++nName;
        Index_1407A0F70 tIndex = pEnum->FindName(pText, nName);
        if (tIndex.nValue != (*(Index_1407A0F70*)&g_0000000141C48F60).nValue)
        {
            *pValue = pEnum->pEntries[tIndex.nValue].tValue;
            if (nName)
                return nName;
        }
    }

    Text_1407A0F70* pNewName;
    Value_1407A0F70 tValue;
    const unsigned int nRead = sub_00000001407A6C60(pText, nLength, pEnum ? tValue.f : pValue->f, 2, "float2(", nullptr, pFlags);
    if (pEnum)
    {
        Text_1407A0F70* pName = nullptr;
        if (nRead)
        {
            Index_1407A0F70 tIndex = pEnum->FindValue(tValue);
            if (tIndex.nValue != (*(Index_1407A0F70*)&g_0000000141C48F60).nValue)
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
