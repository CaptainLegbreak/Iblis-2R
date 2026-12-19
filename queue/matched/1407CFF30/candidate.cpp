// Ported from D2R 93847 0x0000000140A1F800 by tools/port93847.py (pair: same code, exact). The 93847 comments below are kept.
// 0x00000001407CFF30  blz::vector<unique_ptr> relocation
// D2R-only: moves a blz::vector of owning pointers (to polymorphic objects) into new storage: each pointer moved to
// the destination and nulled, the (now empty) old pointers destroyed, and the old buffer freed through Fog's allocator
// unless it is the inline one (capacity with the sign bit set), clearing the data pointer then.

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);   // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct PolymorphicObject
{
    virtual ~PolymorphicObject();
};

struct OwnedObjectPtr
{
    PolymorphicObject* pObject;

    ~OwnedObjectPtr()
    {
        if (pObject)
        {
            delete pObject;
        }
    }
};

inline void MoveRange(OwnedObjectPtr* pFirst, OwnedObjectPtr* pLast, OwnedObjectPtr* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        PolymorphicObject* pObject = pFirst->pObject;
        pFirst->pObject = nullptr;
        pDest->pObject = pObject;
    }
}

inline void DestroyRange(OwnedObjectPtr* pFirst, OwnedObjectPtr* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~OwnedObjectPtr();
    }
}

struct OwnedObjectVector
{
    OwnedObjectPtr* pData;                           // +0x00
    unsigned long long nSize;                        // +0x08
    long long nCapacity;                             // +0x10

    void MoveTo(OwnedObjectPtr* pDest);
};

// 0x00000001407CFF30
void OwnedObjectVector::MoveTo(OwnedObjectPtr* pDest)
{
    MoveRange(pData, pData + nSize, pDest);

    DestroyRange(pData, pData + nSize);

    if (nCapacity >= 0)
    {
        void* pBlock = pData;
        DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
        pAllocator->pVTable->pfFree(pAllocator, pBlock);
        pData = nullptr;
    }
}
