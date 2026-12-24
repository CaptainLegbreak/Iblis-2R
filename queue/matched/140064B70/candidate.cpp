#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern const char g_000000014165DB40[];   // 0x000000014165DB40

// The generated protobuf message each element starts with (vtable 0x14165DB40).
struct Msg_140064B70
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    void* field1_;                      // 0x18
    void* field2_;                      // 0x20
    void* field3_;                      // 0x28
    void* field4_;                      // 0x30
    int field5_;                        // 0x38

    Msg_140064B70()
        : pVtbl(g_000000014165DB40), _unknown_fields_(0)
    {
        SharedCtor();
    }
    Msg_140064B70(const Msg_140064B70& from)
        : pVtbl(g_000000014165DB40), _unknown_fields_(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    void SharedCtor()
    {
        _cached_size_ = 0;
        field1_ = 0;
        field2_ = 0;
        field3_ = 0;
        field5_ = 0;
        field4_ = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Msg_140064B70& from);   // 0x00000001406B1020
};

// A ring slot: the message and its status.
struct Owned_1406B0350
{
    Msg_140064B70 tMessage;  // 0x00
    int nStatus = 0;                    // 0x40
};
void sub_0000000140065D40(Owned_1406B0350* pFirst, Owned_1406B0350* pLast);   // 0x0000000140065D40

template <class T>
__forceinline void DefaultRange_140064B70(T* pFirst, T* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        new (pFirst) T();
}

struct MessageVector_140064B70
{
    Owned_1406B0350* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Owned_1406B0350* Begin() { return pData; }
    Owned_1406B0350* End() { return pData + nSize; }
    __forceinline void Erase(Owned_1406B0350* pFirst, Owned_1406B0350* pLast)
    {
        if (pFirst != pLast)
        {
            sub_0000000140065D40(pFirst, pLast);
            nSize = pFirst - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x0000000140064B70
void MessageVector_140064B70::Resize(unsigned long long nNewSize)
{
    if (nNewSize < nSize)
    {
        Erase(Begin() + nNewSize, End());
        return;
    }
    if (nNewSize <= nSize)
        return;
    if (nNewSize > nCapacity)
    {
        unsigned long long nGrown = (nCapacity >> 1) + nCapacity;
        if (nGrown < nNewSize)
            nGrown = nNewSize;
        nCapacity = nGrown;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Owned_1406B0350* pNew = (Owned_1406B0350*)pfnAllocate(pAllocator, nGrown * sizeof(Owned_1406B0350), 16);
        Owned_1406B0350* pDest = pNew;
        for (Owned_1406B0350* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Owned_1406B0350(*p);
        sub_0000000140065D40(pData, pData + nSize);
        if (!bNotOwned)
        {
            Owned_1406B0350* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Owned_1406B0350 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Owned_1406B0350();
    nSize = nNewSize;
}
