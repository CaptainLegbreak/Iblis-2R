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

extern const char g_000000014174DB80[];   // 0x000000014174DB80

// protobuf's RepeatedPtrFieldBase.
struct RepeatedPtrField_14015C260
{
    void** elements_;                   // 0x00
    int current_size_;                  // 0x08
    int allocated_size_;                // 0x0C
    int total_size_;                    // 0x10

    RepeatedPtrField_14015C260()
        : elements_(0), current_size_(0), allocated_size_(0), total_size_(0)
    {
    }
};

// The generated protobuf message each element starts with (vtable 0x14174DB80).
struct Msg_14015C260
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    void* field1_;                      // 0x18
    RepeatedPtrField_14015C260 field2_; // 0x20

    Msg_14015C260()
        : pVtbl(g_000000014174DB80), _unknown_fields_(0)
    {
        SharedCtor();
    }
    Msg_14015C260(const Msg_14015C260& from)
        : pVtbl(g_000000014174DB80), _unknown_fields_(0)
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
    void MergeFrom(const Msg_14015C260& from);   // 0x0000000140739820
};

// A ring slot: the message and its status.
struct Message_14015C6A0
{
    Msg_14015C260 tMessage;  // 0x00
    int nStatus = 0;                    // 0x38
};
void sub_000000014015C6A0(Message_14015C6A0* pFirst, Message_14015C6A0* pLast);   // 0x000000014015C6A0

struct MessageVector_14015C260
{
    Message_14015C6A0* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Message_14015C6A0* Begin() { return pData; }
    Message_14015C6A0* End() { return pData + nSize; }
    // Moves [pLast, End()) down over [pFirst, pLast) and destroys what is left at the end.
    __forceinline void Erase(Message_14015C6A0* pFirst, Message_14015C6A0* pLast)
    {
        if (pFirst != pLast)
        {
            Message_14015C6A0* pNewEnd = pFirst;
            for (; pLast != End(); ++pLast, ++pNewEnd)
                *pNewEnd = *pLast;
            sub_000000014015C6A0(pNewEnd, End());
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x000000014015C260
void MessageVector_14015C260::Resize(unsigned long long nNewSize)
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
        Message_14015C6A0* pNew = (Message_14015C6A0*)pfnAllocate(pAllocator, nGrown * sizeof(Message_14015C6A0), 16);
        Message_14015C6A0* pDest = pNew;
        for (Message_14015C6A0* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Message_14015C6A0(*p);
        sub_000000014015C6A0(pData, pData + nSize);
        if (!bNotOwned)
        {
            Message_14015C6A0* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Message_14015C6A0 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Message_14015C6A0();
    nSize = nNewSize;
}
