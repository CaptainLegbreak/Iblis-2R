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

};

// Copies the object held in pSource into the empty storage pDest (0x14006E5A0, inlined by LTCG).
inline void CopyStorage_1404A1050(Storage_14006E5A0* pDest, const Storage_14006E5A0* pSource)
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

struct Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pValue);   // 0x000000014005EF70
// The same object's first slot, its deleting destructor.
struct IP { virtual void Destroy(int nFlags); };

// Destroys what a storage holds.
__forceinline void Clear(Storage_14006E5A0* p)
{
    Target_14006E5A0* pTarget = (*(const unsigned char*)p & 1) ? (Target_14006E5A0*)(p->aWords[0] & ~1ULL) : (Target_14006E5A0*)p;
    if (!pTarget)
        return;
    ((IP*)pTarget)->Destroy(0);
    sub_000000014005EF70((Tagged14005F1C0*)p);
}

// Copies a payload into another slot, keeping suitable small payloads inline.
// 0x00000001404A1050
Storage_14006E5A0* sub_00000001404A1050(Storage_14006E5A0* pTo, const Storage_14006E5A0* pFrom)
{
    // non-original: the parameter through a reference, which gives the allocator call the original's form
    Storage_14006E5A0*& l_pTo = pTo;
    if (pFrom != l_pTo)
    {
        Clear(l_pTo);
        CopyStorage_1404A1050(l_pTo, pFrom);
    }
    return l_pTo;
}
