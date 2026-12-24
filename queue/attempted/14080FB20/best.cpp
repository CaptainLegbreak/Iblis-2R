
#include <string.h>

typedef void (*Free_0000000140614050)(void*, int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the default free function takes the memory and flags of the free hook, as 496 matched units declare it
extern "C" long _InterlockedIncrement(long volatile*);
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

struct Text_14080FB20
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

Text_14080FB20** sub_00000001407E4980(Text_14080FB20** pString, const char* pText, int nLength);   // 0x00000001407E4980
// iblis: differs returns the address of the text pointer it fills; the callers read it from rax

// Drops one reference and frees the text when it was the last one.
inline void Release(Text_14080FB20* pText)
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

struct Index_14080FB20
{
    unsigned int nValue;                    // 0x00
};
extern int g_0000000141D38140;   // 0x0000000141D38140
extern const unsigned short g_0000000141DE7530[256];   // 0x0000000141DE7530

struct Slot_1407EE3F0;
struct Slot_1407EE620;
struct SmallArray_00000001407ECC80;
struct SmallArray_1407FD2C0;
struct Span_1407EE3F0
{
    Slot_1407EE3F0* pData;                  // 0x00
    unsigned int nCount;                    // 0x08
    Span_1407EE3F0(Slot_1407EE3F0* p, unsigned int n) : pData(p), nCount(n) {}
};
void sub_00000001407EE620(Slot_1407EE620* pSlots, int nFirst, int nLast);   // 0x00000001407EE620
void sub_00000001407ECC80(SmallArray_00000001407ECC80* pArray);   // 0x00000001407ECC80
bool sub_00000001407FD2C0(const SmallArray_1407FD2C0* pLeft, const SmallArray_1407FD2C0* pOther);   // 0x00000001407FD2C0

// A growable array of 16-byte entries that keeps its first 4 inside itself.
struct SmallArray_1407EE740
{
    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        Slot_1407EE3F0* pElements;          // 0x08
        unsigned char aInline[4 * 16 + 7];
    };

    SmallArray_1407EE740() : nCountAndFlag(0) {}
    ~SmallArray_1407EE740()
    {
        if (Data2())
            sub_00000001407EE620((Slot_1407EE620*)((int)nCountAndFlag < 0 ? pElements : (Slot_1407EE3F0*)(((unsigned long long)this + 0xF) & ~7ull)), 0, Count());
        sub_00000001407ECC80((SmallArray_00000001407ECC80*)this);
    }
    Slot_1407EE3F0* Data() const
    {
        return (int)nCountAndFlag < 0 ? pElements : (Slot_1407EE3F0*)(((unsigned long long)aInline + 7) & ~7ull);
    }
    Slot_1407EE3F0* Data2() const
    {
        if ((int)nCountAndFlag < 0)
            return pElements;
        return (Slot_1407EE3F0*)(((unsigned long long)aInline + 7) & ~7ull);
    }
    unsigned int Count() const { const unsigned int n = nCountAndFlag; return n & 0x7FFFFFFF; }
    Span_1407EE3F0 All() const { return Span_1407EE3F0(Data(), Count()); }
    void Assign(const Span_1407EE3F0* pOther);   // 0x00000001407EE3F0
    SmallArray_1407EE740& operator=(const SmallArray_1407EE740& tOther)
    {
        if (&tOther != this)
        {
            const unsigned int n = tOther.Count(); const Span_1407EE3F0 tSpan(tOther.Data(), n);
            Assign(&tSpan);
        }
        return *this;
    }
    bool operator==(const SmallArray_1407EE740& tOther) const
    {
        return sub_00000001407FD2C0((const SmallArray_1407FD2C0*)this, (const SmallArray_1407FD2C0*)&tOther);
    }
};

struct Entry_14080FB20
{
    const char* szName;                     // 0x00
    SmallArray_1407EE740 tValue;                 // 0x08
};

struct Enum_14080FB20
{
    const Entry_14080FB20* pEntries;        // 0x00
    unsigned int nCount;                    // 0x08

    Index_14080FB20 FindName(const char* pText, unsigned int nLength) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const char* const szName = pEntries[i].szName;
            if (!strncmp(szName, pText, nLength))
                return Index_14080FB20{ i };
        }
        return (*(Index_14080FB20*)&g_0000000141D38140);
    }
    Index_14080FB20 FindValue(const SmallArray_1407EE740& tValue) const
    {
        const unsigned int nEntries = nCount;
        unsigned int i = 0;
        if (nEntries)
        {
            const Entry_14080FB20* const pFirst = pEntries;
            do
            {
                if (pFirst[i].tValue == tValue)
                    return Index_14080FB20{ i };
            } while (++i < nEntries);
        }
        return (*(Index_14080FB20*)&g_0000000141D38140);
    }
};

unsigned int sub_000000014080C4E0(const char* pText, unsigned int nLength, unsigned int nUnread, unsigned int* pFlags, SmallArray_1407EE740* pValue);   // 0x000000014080C4E0
void sub_0000000140806280(unsigned int* pFlags, void* p2, ...);   // 0x0000000140806280

// Finds the name the text starts with and writes its value. Returns the length of the name, 0 when there is none.
inline unsigned int ReadName(const Enum_14080FB20* pEnum, const char* pText, SmallArray_1407EE740& tValue)
{
    unsigned int nName = 0;
    for (unsigned char c = pText[0]; c && (g_0000000141DE7530[c] & 0x880); c = pText[nName])
        ++nName;
    Index_14080FB20 tIndex = pEnum->FindName(pText, nName);
    if (tIndex.nValue == (*(Index_14080FB20*)&g_0000000141D38140).nValue)
        return 0;
    tValue = pEnum->pEntries[tIndex.nValue].tValue;
    return nName;
}

// iblis: std:c++17
// non-original: stands for an inlined helper with a small byte buffer; the buffer is gone, but the arguments kept their home slots.
__forceinline void DroppedBuffer_14080FB20(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Reads a named value of an enumeration or the value itself. Returns the number of characters read, 0 on an error.
// 0x000000014080FB20
unsigned int sub_000000014080FB20(const char* pText, unsigned int nLength, unsigned int nType, unsigned int* pFlags, SmallArray_1407EE740* pValue, const Enum_14080FB20* pEnum)
{
    DroppedBuffer_14080FB20(3);
    if (pEnum)
    {
        const unsigned int nName = ReadName(pEnum, pText, *pValue);
        if (nName)
            return nName;
    }

    Text_14080FB20* pNewName;
    SmallArray_1407EE740 tValue;
    const unsigned int nRead = sub_000000014080C4E0(pText, nLength, 0, pFlags, pEnum ? &tValue : pValue);
    if (pEnum)
    {
        Text_14080FB20* pName = nullptr;
        if (nRead)
        {
            Index_14080FB20 tIndex = pEnum->FindValue(tValue);
            if (tIndex.nValue != (*(Index_14080FB20*)&g_0000000141D38140).nValue)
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
