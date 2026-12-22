// Makes a shared console variable that holds a text: the variable and its reference counts in one engine allocation.
#include "D2R/Allocator.h"

extern void* g_00000001417F7198[];   // 0x00000001417F7198

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    long long aInline[3];                   // 0x18, the inline text buffer
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct TextView_141324230
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};

// A string built in place from a text view, as the argument it is passed as.
struct Name_141324230 : String_140035890
{
    Name_141324230(const TextView_141324230& tView) { sub_000000014005CDA0(this, tView.pText, tView.nLength); }
    Name_141324230(Name_141324230&&) = delete;
};

// The flags, a class of their own.
struct Flags_141324230
{
    int n;
    Flags_141324230(const Flags_141324230& tOther) : n(tOther.n) {}
};
struct First_141324230;
struct Second_141324230;

// The object the shared pointer holds.
struct Payload_141324230
{
    char aData[0x1C8];

    Payload_141324230(First_141324230* pFirst, Second_141324230* pSecond, Name_141324230 tName, int nValue);   // 0x00000001413264E0
};

// The shared pointer's reference counts.
struct RefCount_141324230
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    __forceinline RefCount_141324230(const void* pTable) : nUses(1), nWeaks(1) { pVtbl = pTable; }
};

// The shared pointer's control block with the object in place.
struct Control_141324230 : RefCount_141324230
{
    Payload_141324230 tObject;              // 0x10

    __forceinline Control_141324230(First_141324230* pFirst, Second_141324230* pSecond, const TextView_141324230& tName, const Flags_141324230& tValue)
        : RefCount_141324230(g_00000001417F7198), tObject(pFirst, pSecond, tName, Flags_141324230(tValue).n) { }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// A shared pointer: the object and its control block.
struct Shared_141324230
{
    Payload_141324230* pObject;             // 0x00
    Control_141324230* pControl;            // 0x08
};

// 0x0000000141324230
Shared_141324230 sub_0000000141324230(First_141324230* pFirst, Second_141324230* pSecond, const TextView_141324230& tName, const int& nValue)
{
    Control_141324230* pControl = new Control_141324230(pFirst, pSecond, tName, (const Flags_141324230&)nValue);
    Shared_141324230 tShared;
    tShared.pObject = &pControl->tObject;
    tShared.pControl = pControl;
    return tShared;
}
