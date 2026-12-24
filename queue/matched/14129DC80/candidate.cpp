// Makes a shared console variable that holds a text: the variable and its reference counts in one engine allocation.
#include "D2R/Allocator.h"

extern void* g_0000000141709BC8[];   // 0x0000000141709BC8

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    long long aInline[3];                   // 0x18, the inline text buffer
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct TextView_14129DC80
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};

// A string built in place from a text view, as the argument it is passed as.
struct Name_14129DC80 : String_1400357E0
{
    Name_14129DC80(const TextView_14129DC80& tView) { sub_000000014005CDB0(this, tView.pText, tView.nLength); }
    Name_14129DC80(Name_14129DC80&&) = delete;
};

// The flags, a class of their own.
struct Flags_14129DC80
{
    int n;
    Flags_14129DC80(const Flags_14129DC80& tOther) : n(tOther.n) {}
};
struct First_14129DC80;
struct Second_14129DC80;

// The object the shared pointer holds.
struct Payload_14129DC80
{
    char aData[0x1C8];

    Payload_14129DC80(First_14129DC80* pFirst, Second_14129DC80* pSecond, Name_14129DC80 tName, int nValue);   // 0x000000014129FF30
};

// The shared pointer's reference counts.
struct RefCount_14129DC80
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    __forceinline RefCount_14129DC80(const void* pTable) : nUses(1), nWeaks(1) { pVtbl = pTable; }
};

// The shared pointer's control block with the object in place.
struct Control_14129DC80 : RefCount_14129DC80
{
    Payload_14129DC80 tObject;              // 0x10

    __forceinline Control_14129DC80(First_14129DC80* pFirst, Second_14129DC80* pSecond, const TextView_14129DC80& tName, const Flags_14129DC80& tValue)
        : RefCount_14129DC80(g_0000000141709BC8), tObject(pFirst, pSecond, tName, Flags_14129DC80(tValue).n) { }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// A shared pointer: the object and its control block.
struct Shared_14129DC80
{
    Payload_14129DC80* pObject;             // 0x00
    Control_14129DC80* pControl;            // 0x08
};

// 0x000000014129DC80
Shared_14129DC80 sub_000000014129DC80(First_14129DC80* pFirst, Second_14129DC80* pSecond, const TextView_14129DC80& tName, const int& nValue)
{
    Control_14129DC80* pControl = new Control_14129DC80(pFirst, pSecond, tName, (const Flags_14129DC80&)nValue);
    Shared_14129DC80 tShared;
    tShared.pObject = &pControl->tObject;
    tShared.pControl = pControl;
    return tShared;
}
