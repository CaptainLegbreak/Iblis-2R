#include <intrin.h>
#include <new>
struct IAllocator_415AEB00;
struct IAllocatorVtbl_415AEB00
{
    void* p0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
struct IAllocator_415AEB00 { IAllocatorVtbl_415AEB00* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1404DA380;
struct StringView_1404DA380;
String_1404DA380* sub_00000001404DA380(String_1404DA380* pString, const StringView_1404DA380* pSource);   // 0x00000001404DA380
struct Payload_14025E210
{
    char aData[0xB8];
    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
};
struct Name_14059CD40
{
    unsigned long long aData[9];
    __forceinline Name_14059CD40(const Name_14059CD40& t) { sub_00000001404DA380((String_1404DA380*)this, (const StringView_1404DA380*)&t); }
};
struct Counted_14059CD40
{
    char pad00[0xC4];
    long nUses;                             // 0xC4
};
struct Ref_14059CD40
{
    Counted_14059CD40* p;                          // 0x00
    __forceinline Ref_14059CD40(const Ref_14059CD40& t) : p(t.p) { if (p) _InterlockedIncrement(&p->nUses); }
};
struct Part_14059CD40
{
    int n00;                                // 0x000
    int n04;                                // 0x004
    int n08;                                // 0x008
    Payload_14025E210 tPath;                // 0x010
    Name_14059CD40 tName;                          // 0x0C8
    Ref_14059CD40 tRef;                            // 0x110
};
inline Part_14059CD40* UninitializedCopy(const Part_14059CD40* pFirst, const Part_14059CD40* pLast, Part_14059CD40* pOut) { for (; pFirst != pLast; ++pOut, ++pFirst) ::new (static_cast<void*>(pOut)) Part_14059CD40(*pFirst); return pOut; }
struct Parts_14059CD40
{
    Part_14059CD40* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Parts_14059CD40(const Parts_14059CD40& t) : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) { Copy(t.pData, t.pData + t.nSize); }
    __forceinline void Copy(const Part_14059CD40* pFirst, const Part_14059CD40* pLast)
    {
        const unsigned long long n = pLast - pFirst;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfn)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Allocate; Part_14059CD40* pOut = static_cast<Part_14059CD40*>(pfn(pAllocator, n * sizeof(Part_14059CD40), 16));
        pData = pOut; nCapacity = n; bNotOwned = 0;
        for (; pFirst != pLast; ++pFirst, ++pOut) ::new (static_cast<void*>(pOut)) Part_14059CD40(*pFirst);
        nSize = n;
    }
};
struct Model_14059CD40
{
    Parts_14059CD40 tParts;                        // 0x000
    Payload_14025E210 tPath;                // 0x018
    Name_14059CD40 tName;                          // 0x0D0
    Ref_14059CD40 tRef;                            // 0x118

    Model_14059CD40(const Model_14059CD40& t);
};

// 0x000000014059CD40
Model_14059CD40::Model_14059CD40(const Model_14059CD40& t) : tParts(t.tParts), tPath(t.tPath), tName(t.tName), tRef(t.tRef) {}
