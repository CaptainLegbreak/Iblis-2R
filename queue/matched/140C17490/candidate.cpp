#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern const void* g_00000001416B9DD0[];   // 0x00000001416B9DD0

// protobuf's RepeatedPtrFieldBase.
struct Repeated_140C17490
{
    void** elements_;                       // 0x00
    int current_size_;                      // 0x08
    int allocated_size_;                    // 0x0C
    int total_size_;                        // 0x10

    Repeated_140C17490() : elements_(0), current_size_(0), allocated_size_(0), total_size_(0) {}
};

// A generated protobuf (2.x) message.
struct Message_140C17490
{
    const void* pVtbl;                      // 0x00
    void* _unknown_fields_;                 // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    void* field1_;                          // 0x18
    Repeated_140C17490 field2_;                     // 0x20
    Repeated_140C17490 field3_;                     // 0x38
    void* field4_;                          // 0x50
    void* field5_;                          // 0x58
    void* field6_;                          // 0x60

    Message_140C17490() : pVtbl((const char*)g_00000001416B9DD0), _unknown_fields_(0) { SharedCtor(); }
    Message_140C17490(const Message_140C17490& from) : pVtbl((const char*)g_00000001416B9DD0), _unknown_fields_(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    void SharedCtor()
    {
        _cached_size_ = 0;
        field1_ = 0;
        field4_ = 0;
        field5_ = 0;
        field6_ = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Message_140C17490& from);   // 0x0000000140CFA700
};

struct Entry_140C17490
{
    Message_140C17490 tMessage;                     // 0x00
    int nStatus = 0;                        // 0x68
};
void sub_0000000140C199C0(Entry_140C17490* pFirst, Entry_140C17490* pLast);   // 0x0000000140C199C0

inline void Destroy(Entry_140C17490* pFirst, Entry_140C17490* pLast) { sub_0000000140C199C0(pFirst, pLast); }

struct Vector_140C17490
{
    Entry_140C17490* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Entry_140C17490* Begin() { return pData; }
    Entry_140C17490* End() { return pData + nSize; }
    // Moves [pLast, End()) down to pFirst.
    __forceinline void Erase(Entry_140C17490* pFirst, Entry_140C17490* pLast)
    {
        if (pFirst != pLast)
        {
            Entry_140C17490* pNewEnd = pFirst;
            for (; pLast != End(); ++pLast, ++pNewEnd)
                *pNewEnd = *pLast;
            Destroy(pNewEnd, End());
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: drops the elements past the new size, or grows (by half again at least).
// 0x0000000140C17490
void Vector_140C17490::Resize(unsigned long long nNewSize)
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
        Entry_140C17490* pNew = (Entry_140C17490*)pfnAllocate(pAllocator, nGrown * sizeof(Entry_140C17490), 16);
        Entry_140C17490* pDest = pNew;
        for (Entry_140C17490 *p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Entry_140C17490(*p);
        Destroy(pData, pData + nSize);
        if (!bNotOwned)
        {
            Entry_140C17490* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Entry_140C17490 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Entry_140C17490();
    nSize = nNewSize;
}
