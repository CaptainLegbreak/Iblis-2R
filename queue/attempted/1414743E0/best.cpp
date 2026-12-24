#include "D2R/Allocator.h"

extern "C" int __cdecl memcmp(const void* pFirst, const void* pSecond, unsigned long long nSize);

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1414743E0;
void sub_000000014005CDB0(String_1414743E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
// iblis: differs same layout as String_1400357E0, viewed with a signed capacity

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_1414743E0
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    String_1414743E0()
    {
        pData = aInline;
        nLength = 0;
        nCapacity = (long long)0x800000000000000Full;
        aInline[0] = 0;
    }
    String_1414743E0(const String_1414743E0& tOther) { sub_000000014005CDB0(this, tOther.pData, tOther.nLength); }
    __forceinline ~String_1414743E0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

inline int Compare(const String_1414743E0& a, const String_1414743E0& b)
{
    unsigned long long n = b.nLength < a.nLength ? b.nLength : a.nLength;
    int nResult = 0;
    if (n)
        nResult = memcmp(a.pData, b.pData, n);
    if (nResult == 0)
        nResult = (int)(a.nLength - b.nLength);
    return nResult;
}
inline bool operator==(const String_1414743E0& a, const String_1414743E0& b) { return Compare(a, b) == 0; }

struct Value_1414743E0
{
    String_1414743E0 tName;                 // 0x00
    unsigned long long nKey;                // 0x28
    String_1414743E0 tText;                 // 0x30

    Value_1414743E0() : nKey(0) {}
    Value_1414743E0(const String_1414743E0& name, unsigned long long key, const String_1414743E0& text)
        : tName(name), nKey(key), tText(text) {}

    bool operator==(const Value_1414743E0& o) const { return tText == o.tText && nKey == o.nKey && tName == o.tName; }
};

struct Object_1414743E0
{
    virtual void Slot0();
    virtual bool Apply(const Value_1414743E0& tValue);

    char unk0x008[0x50];
    Value_1414743E0 tValue;                 // 0x58

    bool sub_00000001414743E0(const unsigned long long* pKey);
};

// 0x00000001414743E0
bool Object_1414743E0::sub_00000001414743E0(const unsigned long long* pKey)
{
    {
        Value_1414743E0 tEmpty;
        if (tValue == tEmpty)
            return false;
    }
    Value_1414743E0 tNew(tValue.tName, *pKey, tValue.tText);
    return Apply(tNew);
}
