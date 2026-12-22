// 0x00000001400D4B00  resize of a vector of protobuf messages (protobuf, element 0x68 bytes)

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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_000000014174C638[];   // 0x000000014174C638

// protobuf's RepeatedPtrFieldBase.
struct RepeatedPtrField_1400D4B00
{
    void** elements_;                   // 0x00
    int current_size_;                  // 0x08
    int allocated_size_;                // 0x0C
    int total_size_;                    // 0x10

    RepeatedPtrField_1400D4B00()
        : elements_(0), current_size_(0), allocated_size_(0), total_size_(0)
    {
    }
};

// The generated protobuf message each element starts with (vtable 0x14174C638).
struct Message_000000014072EDD0
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    void* field1_;                      // 0x18
    RepeatedPtrField_1400D4B00 field2_; // 0x20
    void* field3_;                      // 0x38
    void* field4_;                      // 0x40
    void* field5_;                      // 0x48
    void* field6_;                      // 0x50
    void* field7_;                      // 0x58

    Message_000000014072EDD0()
        : pVtbl(g_000000014174C638), _unknown_fields_(0)
    {
        SharedCtor();
    }
    Message_000000014072EDD0(const Message_000000014072EDD0& from)
        : pVtbl(g_000000014174C638), _unknown_fields_(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    void SharedCtor()
    {
        _cached_size_ = 0;
        field1_ = 0;
        field3_ = 0;
        field4_ = 0;
        field5_ = 0;
        field6_ = 0;
        field7_ = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Message_000000014072EDD0& from);   // 0x000000014072EDD0
};

// A ring slot: the message and its status.
struct Message_14072DD50
{
    Message_000000014072EDD0 tMessage;  // 0x00
    int nStatus = 0;                    // 0x60
};
void sub_000000014072DD50(Message_14072DD50* pMessage);   // 0x000000014072DD50

// Destroys [pFirst, pLast) one element at a time (inlined).
inline void DestroyRange_1400D4B00(Message_14072DD50* pFirst, Message_14072DD50* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_000000014072DD50(pFirst);
}

struct MessageVector_1400D4B00
{
    Message_14072DD50* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Message_14072DD50* Begin() { return pData; }
    Message_14072DD50* End() { return pData + nSize; }
    // Moves [pLast, End()) down over [pFirst, pLast) and destroys what is left at the end.
    __forceinline void Erase(Message_14072DD50* pFirst, Message_14072DD50* pLast)
    {
        if (pFirst != pLast)
        {
            Message_14072DD50* pNewEnd = pFirst;
            for (; pLast != End(); ++pLast, ++pNewEnd)
                *pNewEnd = *pLast;
            DestroyRange_1400D4B00(pNewEnd, End());
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x00000001400D4B00
void MessageVector_1400D4B00::Resize(unsigned long long nNewSize)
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
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Message_14072DD50* pNew = (Message_14072DD50*)pfnAllocate(pAllocator, nGrown * sizeof(Message_14072DD50), 16);
        Message_14072DD50* pDest = pNew;
        for (Message_14072DD50* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Message_14072DD50(*p);
        DestroyRange_1400D4B00(pData, pData + nSize);
        if (!bNotOwned)
        {
            Message_14072DD50* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Message_14072DD50 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Message_14072DD50();
    nSize = nNewSize;
}
