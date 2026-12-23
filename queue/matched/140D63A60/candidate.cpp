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

};

// The object a storage holds, or null.
__forceinline Target_1400781C0* Get_140D63A60(const Storage_1400781C0* p)
{
    return (*(const unsigned char*)p & 1) ? (Target_1400781C0*)(p->aWords[0] & ~1ULL) : (Target_1400781C0*)p;
}

// Copies the object held in pSource into the empty storage pDest (0x1400781C0, inlined by LTCG).
inline void CopyStorage_140D63A60(Storage_1400781C0* pDest, const Storage_1400781C0* pSource)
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

struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pValue);   // 0x000000014005F1C0
// The same object's first slot, its deleting destructor.
struct IP { virtual void Destroy(int nFlags); };

// Destroys what a storage holds.
__forceinline void Clear(Storage_1400781C0* p)
{
    Target_1400781C0* pTarget = (*(const unsigned char*)p & 1) ? (Target_1400781C0*)(p->aWords[0] & ~1ULL) : (Target_1400781C0*)p;
    if (!pTarget)
        return;
    ((IP*)pTarget)->Destroy(0);
    sub_000000014005F1C0((Tagged14005F1C0*)p);
}

struct Owner_140D63A60
{
    char unk0x00[0x10];
    Storage_1400781C0 tCallback;            // 0x10

    bool SetOnce(const Storage_1400781C0* pFrom);
};

// Copies a callable into the owner's slot when there is none in it yet. Returns whether it did.
// 0x0000000140D63A60
bool Owner_140D63A60::SetOnce(const Storage_1400781C0* pFrom)
{
    Storage_1400781C0* const pTo = &tCallback;
    if (Get_140D63A60(pTo))
        return false;
    if (pFrom != pTo)
    {
        Clear(pTo);
        CopyStorage_140D63A60(pTo, pFrom);
    }
    return true;
}
