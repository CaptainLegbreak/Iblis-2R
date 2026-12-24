// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Layout_14006E5A0
{
    unsigned long long nSize;       // 0x00
    unsigned long long nAlign;      // 0x08
    bool bInline;                   // 0x10
};

// The type-erased object held in a callable's storage.
class Target_14006E5A0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void GetLayout(Layout_14006E5A0* pLayout);   // +0x10
    virtual void Slot3();
    virtual void CopyTo(void* pMemory);                  // +0x20
};

// Storage of 0x28 bytes: holds the object itself, or a pointer to it on the heap with the low bit set.
struct Storage_14006E5A0
{
    unsigned long long aWords[5];

    Storage_14006E5A0(const Storage_14006E5A0& other);
};

// Copies the object held in pSource into the empty storage pDest (0x14006E5A0, inlined by LTCG).
inline void CopyStorage_140486450(Storage_14006E5A0* pDest, const Storage_14006E5A0* pSource)
{
    Target_14006E5A0* pTarget = (*(const unsigned char*)pSource & 1)
        ? (Target_14006E5A0*)(pSource->aWords[0] & ~1ULL) : (Target_14006E5A0*)pSource;
    if (!pTarget)
        return;
    Layout_14006E5A0 tLayout;
    pTarget->GetLayout(&tLayout);
    unsigned long long nSize = tLayout.nSize;
    void* pMemory;
    if (tLayout.bInline && nSize <= 0x28 && tLayout.nAlign <= 8)
    {
        pMemory = pDest;
    }
    else
    {
        pMemory = sub_0000000140B3AC60()->Allocate(nSize, 0x10);
        if (pMemory != pDest)
            pDest->aWords[0] = (unsigned long long)pMemory | 1;
    }
    pTarget->CopyTo(pMemory);
}

// Empty, then a copy of what the other storage holds.
inline Storage_14006E5A0::Storage_14006E5A0(const Storage_14006E5A0& other)
{
    aWords[0] = 1;
    CopyStorage_140486450(this, &other);
}

extern void* const g_000000014162CE00[]; // 0x000000014162CE00

// A value with two fields and a type-erased object in 0x28 bytes of storage.
struct Value_140486450
{
    const void* pVtbl;                      // 0x00
    int n08;                                // 0x08
    void* p10;                              // 0x10
    Storage_14006E5A0 tStorage;             // 0x18

    Value_140486450(const Value_140486450& other);
};

// 0x0000000140486450
Value_140486450::Value_140486450(const Value_140486450& other)
    : pVtbl(g_000000014162CE00), n08(other.n08), p10(other.p10), tStorage(other.tStorage)
{
}
