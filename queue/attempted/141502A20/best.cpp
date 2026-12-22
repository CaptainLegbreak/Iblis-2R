#include "D2R/Allocator.h"

extern "C" int __cdecl memcmp(const void* pFirst, const void* pSecond, unsigned long long nSize);

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_141502A20;
void sub_000000014005CDA0(String_141502A20* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
// iblis: differs same layout as String_140035890, viewed with a signed capacity

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_141502A20
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    String_141502A20()
    {
        pData = aInline;
        nLength = 0;
        nCapacity = (long long)0x800000000000000Full;
        aInline[0] = 0;
    }
    String_141502A20(const String_141502A20& tOther) { sub_000000014005CDA0(this, tOther.pData, tOther.nLength); }
    __forceinline ~String_141502A20()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

inline int Compare(const String_141502A20& a, const String_141502A20& b)
{
    unsigned long long n = b.nLength < a.nLength ? b.nLength : a.nLength;
    int nResult = 0;
    if (n)
        nResult = memcmp(a.pData, b.pData, n);
    if (nResult == 0)
        nResult = (int)(a.nLength - b.nLength);
    return nResult;
}
inline bool operator==(const String_141502A20& a, const String_141502A20& b) { return Compare(a, b) == 0; }

struct Value_141502A20
{
    String_141502A20 tName;                 // 0x00
    unsigned long long nKey;                // 0x28
    String_141502A20 tText;                 // 0x30

    Value_141502A20() : nKey(0) {}
    Value_141502A20(const String_141502A20& name, unsigned long long key, const String_141502A20& text)
        : tName(name), nKey(key), tText(text) {}

    bool operator==(const Value_141502A20& o) const { return tText == o.tText && nKey == o.nKey && tName == o.tName; }
};

struct Object_141502A20
{
    virtual void Slot0();
    virtual bool Apply(const Value_141502A20& tValue);

    char unk0x008[0x50];
    Value_141502A20 tValue;                 // 0x58

    bool sub_0000000141502A20(const unsigned long long* pKey);
};

// 0x0000000141502A20
bool Object_141502A20::sub_0000000141502A20(const unsigned long long* pKey)
{
    {
        Value_141502A20 tEmpty;
        if (tValue == tEmpty)
            return false;
    }
    Value_141502A20 tNew(tValue.tName, *pKey, tValue.tText);
    return Apply(tNew);
}
