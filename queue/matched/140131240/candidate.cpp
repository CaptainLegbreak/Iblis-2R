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

extern const char g_0000000141660FC8[];   // 0x0000000141660FC8

// protobuf's RepeatedPtrFieldBase.
struct RepeatedPtrField_140131240
{
    void** elements_;                   // 0x00
    int current_size_;                  // 0x08
    int allocated_size_;                // 0x0C
    int total_size_;                    // 0x10

    RepeatedPtrField_140131240()
        : elements_(0), current_size_(0), allocated_size_(0), total_size_(0)
    {
    }
};

// The generated protobuf message each element starts with (vtable 0x141660FC8).
struct Msg_140131240
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    void* field1_;                      // 0x18
    RepeatedPtrField_140131240 field2_; // 0x20

    Msg_140131240()
        : pVtbl(g_0000000141660FC8), _unknown_fields_(0)
    {
        SharedCtor();
    }
    Msg_140131240(const Msg_140131240& from)
        : pVtbl(g_0000000141660FC8), _unknown_fields_(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    void SharedCtor()
    {
        _cached_size_ = 0;
        field1_ = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Msg_140131240& from);   // 0x00000001406C9B20
};

// A ring slot: the message and its status.
struct Message_140131680
{
    Msg_140131240 tMessage;  // 0x00
    int nStatus = 0;                    // 0x38
};
void sub_0000000140131680(Message_140131680* pFirst, Message_140131680* pLast);   // 0x0000000140131680

struct MessageVector_140131240
{
    Message_140131680* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Message_140131680* Begin() { return pData; }
    Message_140131680* End() { return pData + nSize; }
    // Moves [pLast, End()) down over [pFirst, pLast) and destroys what is left at the end.
    __forceinline void Erase(Message_140131680* pFirst, Message_140131680* pLast)
    {
        if (pFirst != pLast)
        {
            Message_140131680* pNewEnd = pFirst;
            for (; pLast != End(); ++pLast, ++pNewEnd)
                *pNewEnd = *pLast;
            sub_0000000140131680(pNewEnd, End());
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x0000000140131240
void MessageVector_140131240::Resize(unsigned long long nNewSize)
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
        Message_140131680* pNew = (Message_140131680*)pfnAllocate(pAllocator, nGrown * sizeof(Message_140131680), 16);
        Message_140131680* pDest = pNew;
        for (Message_140131680* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Message_140131680(*p);
        sub_0000000140131680(pData, pData + nSize);
        if (!bNotOwned)
        {
            Message_140131680* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Message_140131680 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Message_140131680();
    nSize = nNewSize;
}
