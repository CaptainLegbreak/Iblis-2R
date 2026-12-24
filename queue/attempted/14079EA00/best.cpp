
#include <string.h>

typedef void (*Free_00000001405A5060)(void*, int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the default free function takes the memory and flags of the free hook, as 496 matched units declare it
extern "C" long _InterlockedIncrement(long volatile*);
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

struct Text_14079EA00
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

Text_14079EA00** sub_0000000140773860(Text_14079EA00** pString, const char* pText, int nLength);   // 0x0000000140773860
// iblis: differs returns the address of the text pointer it fills; the callers read it from rax

// Drops one reference and frees the text when it was the last one.
inline void Release(Text_14079EA00* pText)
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

struct Index_14079EA00
{
    unsigned int nValue;                    // 0x00
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern const unsigned short g_0000000141CF8320[256];   // 0x0000000141CF8320

struct Slot_14077D2D0;
struct Slot_14077D500;
struct SmallArray_000000014077BB60;
struct SmallArray_14078C1A0;
struct Span_14077D2D0
{
    Slot_14077D2D0* pData;                  // 0x00
    unsigned int nCount;                    // 0x08
    Span_14077D2D0(Slot_14077D2D0* p, unsigned int n) : pData(p), nCount(n) {}
};
void sub_000000014077D500(Slot_14077D500* pSlots, int nFirst, int nLast);   // 0x000000014077D500
void sub_000000014077BB60(SmallArray_000000014077BB60* pArray);   // 0x000000014077BB60
bool sub_000000014078C1A0(const SmallArray_14078C1A0* pLeft, const SmallArray_14078C1A0* pOther);   // 0x000000014078C1A0

// A growable array of 16-byte entries that keeps its first 4 inside itself.
struct SmallArray_14077D620
{
    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        Slot_14077D2D0* pElements;          // 0x08
        unsigned char aInline[4 * 16 + 7];
    };

    SmallArray_14077D620() : nCountAndFlag(0) {}
    ~SmallArray_14077D620()
    {
        if (Data2())
            sub_000000014077D500((Slot_14077D500*)((int)nCountAndFlag < 0 ? pElements : (Slot_14077D2D0*)(((unsigned long long)this + 0xF) & ~7ull)), 0, Count());
        sub_000000014077BB60((SmallArray_000000014077BB60*)this);
    }
    Slot_14077D2D0* Data() const
    {
        return (int)nCountAndFlag < 0 ? pElements : (Slot_14077D2D0*)(((unsigned long long)aInline + 7) & ~7ull);
    }
    Slot_14077D2D0* Data2() const
    {
        if ((int)nCountAndFlag < 0)
            return pElements;
        return (Slot_14077D2D0*)(((unsigned long long)aInline + 7) & ~7ull);
    }
    unsigned int Count() const { const unsigned int n = nCountAndFlag; return n & 0x7FFFFFFF; }
    Span_14077D2D0 All() const { return Span_14077D2D0(Data(), Count()); }
    void Assign(const Span_14077D2D0* pOther);   // 0x000000014077D2D0
    SmallArray_14077D620& operator=(const SmallArray_14077D620& tOther)
    {
        if (&tOther != this)
        {
            const unsigned int n = tOther.Count(); const Span_14077D2D0 tSpan(tOther.Data(), n);
            Assign(&tSpan);
        }
        return *this;
    }
    bool operator==(const SmallArray_14077D620& tOther) const
    {
        return sub_000000014078C1A0((const SmallArray_14078C1A0*)this, (const SmallArray_14078C1A0*)&tOther);
    }
};

struct Entry_14079EA00
{
    const char* szName;                     // 0x00
    SmallArray_14077D620 tValue;                 // 0x08
};

struct Enum_14079EA00
{
    const Entry_14079EA00* pEntries;        // 0x00
    unsigned int nCount;                    // 0x08

    Index_14079EA00 FindName(const char* pText, unsigned int nLength) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const char* const szName = pEntries[i].szName;
            if (!strncmp(szName, pText, nLength))
                return Index_14079EA00{ i };
        }
        return (*(Index_14079EA00*)&g_0000000141C48F60);
    }
    Index_14079EA00 FindValue(const SmallArray_14077D620& tValue) const
    {
        const unsigned int nEntries = nCount;
        unsigned int i = 0;
        if (nEntries)
        {
            const Entry_14079EA00* const pFirst = pEntries;
            do
            {
                if (pFirst[i].tValue == tValue)
                    return Index_14079EA00{ i };
            } while (++i < nEntries);
        }
        return (*(Index_14079EA00*)&g_0000000141C48F60);
    }
};

unsigned int sub_000000014079B3C0(const char* pText, unsigned int nLength, unsigned int nUnread, unsigned int* pFlags, SmallArray_14077D620* pValue);   // 0x000000014079B3C0
void sub_0000000140795160(unsigned int* pFlags, void* p2, ...);   // 0x0000000140795160

// Finds the name the text starts with and writes its value. Returns the length of the name, 0 when there is none.
inline unsigned int ReadName(const Enum_14079EA00* pEnum, const char* pText, SmallArray_14077D620& tValue)
{
    unsigned int nName = 0;
    for (unsigned char c = pText[0]; c && (g_0000000141CF8320[c] & 0x880); c = pText[nName])
        ++nName;
    Index_14079EA00 tIndex = pEnum->FindName(pText, nName);
    if (tIndex.nValue == (*(Index_14079EA00*)&g_0000000141C48F60).nValue)
        return 0;
    tValue = pEnum->pEntries[tIndex.nValue].tValue;
    return nName;
}

// iblis: std:c++17
// non-original: stands for an inlined helper with a small byte buffer; the buffer is gone, but the arguments kept their home slots.
__forceinline void DroppedBuffer_14079EA00(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Reads a named value of an enumeration or the value itself. Returns the number of characters read, 0 on an error.
// 0x000000014079EA00
unsigned int sub_000000014079EA00(const char* pText, unsigned int nLength, unsigned int nType, unsigned int* pFlags, SmallArray_14077D620* pValue, const Enum_14079EA00* pEnum)
{
    DroppedBuffer_14079EA00(3);
    if (pEnum)
    {
        const unsigned int nName = ReadName(pEnum, pText, *pValue);
        if (nName)
            return nName;
    }

    Text_14079EA00* pNewName;
    SmallArray_14077D620 tValue;
    const unsigned int nRead = sub_000000014079B3C0(pText, nLength, 0, pFlags, pEnum ? &tValue : pValue);
    if (pEnum)
    {
        Text_14079EA00* pName = nullptr;
        if (nRead)
        {
            Index_14079EA00 tIndex = pEnum->FindValue(tValue);
            if (tIndex.nValue != (*(Index_14079EA00*)&g_0000000141C48F60).nValue)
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
