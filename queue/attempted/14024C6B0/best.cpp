using U64 = unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct Allocator_14024C6B0;
struct AllocTable_14024C6B0
{
    void* pSlot0;
    void* (*pAllocate)(Allocator_14024C6B0*, U64, U64);
};
struct Allocator_14024C6B0
{
    AllocTable_14024C6B0* pTable;
};
// non-original allocator-slot physical ABI model, canonical accessor retained.
static inline void* Allocate_14024C6B0(U64 nBytes)
{
    Allocator_14024C6B0* pAllocator = reinterpret_cast<Allocator_14024C6B0*>(sub_0000000140BB4BD0());
    auto pfn = pAllocator->pTable->pAllocate;
    return pfn(pAllocator, nBytes, 16);
}

struct Entry_14024C6B0
{
    unsigned char aBytes[0xC8];
};

struct Array_14024C6B0
{
    Entry_14024C6B0* pData;             // 0x00
    U64 nSize;                          // 0x08
    U64 nCapacity : 63;                 // 0x10
    U64 bInline : 1;

    void MoveFrom(Array_14024C6B0&& other);
};

// Takes over other's heap buffer, or copies its entries when other uses inline storage.
// 0x000000014024C6B0
void Array_14024C6B0::MoveFrom(Array_14024C6B0&& other)
{
    if (!other.bInline)
    {
        bInline = 0;
        pData = other.pData;
        nSize = other.nSize;
        nCapacity = other.nCapacity;
        other.pData = nullptr;
        other.nSize = 0;
        other.nCapacity = 0;
        return;
    }

    nSize = 0;
    Entry_14024C6B0* pSource = other.pData;
    Entry_14024C6B0* pEnd = other.pData + other.nSize;
    U64 nCount = pEnd - pSource;
    if (nCount > nCapacity || !bInline)
    {
        pData = static_cast<Entry_14024C6B0*>(Allocate_14024C6B0(nCount * sizeof(Entry_14024C6B0)));
        bInline = 0;
        nCapacity = nCount;
    }
    Entry_14024C6B0* pTarget = pData;
    for (; pSource != pEnd; ++pSource, ++pTarget)
        *pTarget = *pSource;
    nSize = nCount;
}
