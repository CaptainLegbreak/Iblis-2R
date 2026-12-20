// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Layout_1400781C0
{
    unsigned long long nSize;       // 0x00
    unsigned long long nAlign;      // 0x08
    bool bInline;                   // 0x10
};

// The type-erased object held in a callable's storage.
class Target_1400781C0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void GetLayout(Layout_1400781C0* pLayout);   // +0x10
    virtual void Slot3();
    virtual void CopyTo(void* pMemory);                  // +0x20
};

// Storage of 0x28 bytes: holds the object itself, or a pointer to it on the heap with the low bit set.
struct Storage_1400781C0
{
    unsigned long long aWords[5];

    Storage_1400781C0(const Storage_1400781C0& other);
};

// Copies the object held in pSource into the empty storage pDest (0x1400781C0, inlined by LTCG).
inline void CopyStorage_140C80D50(Storage_1400781C0* pDest, const Storage_1400781C0* pSource)
{
    Target_1400781C0* pTarget = (*(const unsigned char*)pSource & 1)
        ? (Target_1400781C0*)(pSource->aWords[0] & ~1ULL) : (Target_1400781C0*)pSource;
    if (!pTarget)
        return;
    Layout_1400781C0 tLayout;
    pTarget->GetLayout(&tLayout);
    unsigned long long nSize = tLayout.nSize;
    void* pMemory;
    if (tLayout.bInline && nSize <= 0x28 && tLayout.nAlign <= 8)
    {
        pMemory = pDest;
    }
    else
    {
        pMemory = sub_0000000140BB4BD0()->Allocate(nSize, 0x10);
        if (pMemory != pDest)
            pDest->aWords[0] = (unsigned long long)pMemory | 1;
    }
    pTarget->CopyTo(pMemory);
}

// Empty, then a copy of what the other storage holds.
inline Storage_1400781C0::Storage_1400781C0(const Storage_1400781C0& other)
{
    aWords[0] = 1;
    CopyStorage_140C80D50(this, &other);
}

// A value with a type byte and a type-erased object in 0x28 bytes of storage.
struct Value_140C80D50
{
    unsigned char nType;                    // 0x00
    Storage_1400781C0 tStorage;             // 0x08

    Value_140C80D50(const Value_140C80D50& other);
};

// 0x0000000140C80D50
Value_140C80D50::Value_140C80D50(const Value_140C80D50& other)
    : nType(other.nType), tStorage(other.tStorage)
{
}
