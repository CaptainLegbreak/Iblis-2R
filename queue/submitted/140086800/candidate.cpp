// 0x0000000140086800  resize of a vector of protobuf messages (protobuf, element 0x68 bytes)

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

extern const char g_000000014174BE00[];   // 0x000000014174BE00

// protobuf's RepeatedPtrFieldBase.
struct RepeatedPtrField_140086800
{
    void** elements_;                   // 0x00
    int current_size_;                  // 0x08
    int allocated_size_;                // 0x0C
    int total_size_;                    // 0x10

    RepeatedPtrField_140086800()
        : elements_(0), current_size_(0), allocated_size_(0), total_size_(0)
    {
    }
};

// The generated protobuf message each element starts with (vtable 0x14174BE00).
struct Message_000000014072B130
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    void* field1_;                      // 0x18
    RepeatedPtrField_140086800 field2_; // 0x20
    void* field3_;                      // 0x38
    void* field4_;                      // 0x40
    void* field5_;                      // 0x48
    void* field6_;                      // 0x50
    void* field7_;                      // 0x58

    Message_000000014072B130()
        : pVtbl(g_000000014174BE00), _unknown_fields_(0)
    {
        SharedCtor();
    }
    Message_000000014072B130(const Message_000000014072B130& from)
        : pVtbl(g_000000014174BE00), _unknown_fields_(0)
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
    void MergeFrom(const Message_000000014072B130& from);   // 0x000000014072B130
};

// A ring slot: the message and its status.
struct Message_14072A210
{
    Message_000000014072B130 tMessage;  // 0x00
    int nStatus = 0;                    // 0x60
};
void sub_000000014072A210(Message_14072A210* pMessage);   // 0x000000014072A210

// Destroys [pFirst, pLast) one element at a time (inlined).
inline void DestroyRange_140086800(Message_14072A210* pFirst, Message_14072A210* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_000000014072A210(pFirst);
}

struct MessageVector_140086800
{
    Message_14072A210* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Message_14072A210* Begin() { return pData; }
    Message_14072A210* End() { return pData + nSize; }
    // Moves [pLast, End()) down over [pFirst, pLast) and destroys what is left at the end.
    __forceinline void Erase(Message_14072A210* pFirst, Message_14072A210* pLast)
    {
        if (pFirst != pLast)
        {
            Message_14072A210* pNewEnd = pFirst;
            for (; pLast != End(); ++pLast, ++pNewEnd)
                *pNewEnd = *pLast;
            DestroyRange_140086800(pNewEnd, End());
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x0000000140086800
void MessageVector_140086800::Resize(unsigned long long nNewSize)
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
        Message_14072A210* pNew = (Message_14072A210*)pfnAllocate(pAllocator, nGrown * sizeof(Message_14072A210), 16);
        Message_14072A210* pDest = pNew;
        for (Message_14072A210* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Message_14072A210(*p);
        DestroyRange_140086800(pData, pData + nSize);
        if (!bNotOwned)
        {
            Message_14072A210* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Message_14072A210 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Message_14072A210();
    nSize = nNewSize;
}
