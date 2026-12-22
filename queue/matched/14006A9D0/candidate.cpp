// Ported by tools/clone_port.py from the verified 0x000000014006A5D0 (MessageVector_14006A9D0::Resize): the same code once relocations are masked.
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

extern const char g_0000000141748A20[];   // 0x0000000141748A20

// The generated protobuf message each element starts with (vtable 0x141748A20).
struct Message_0000000140712E90
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    void* field1_;                      // 0x18
    void* field2_;                      // 0x20
    void* field3_;                      // 0x28
    void* field4_;                      // 0x30

    Message_0000000140712E90()
        : pVtbl(g_0000000141748A20), _unknown_fields_(0)
    {
        SharedCtor();
    }
    Message_0000000140712E90(const Message_0000000140712E90& from)
        : pVtbl(g_0000000141748A20), _unknown_fields_(0)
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
        field4_ = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Message_0000000140712E90& from);   // 0x0000000140712E90
};

// A ring slot: the message and its status.
struct Message_14006B760
{
    Message_0000000140712E90 tMessage;  // 0x00
    int nStatus = 0;                    // 0x38
};
void sub_000000014006B760(Message_14006B760* pFirst, Message_14006B760* pLast);   // 0x000000014006B760

struct MessageVector_14006A9D0
{
    Message_14006B760* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Message_14006B760* Begin() { return pData; }
    Message_14006B760* End() { return pData + nSize; }
    // Moves [pLast, End()) down over [pFirst, pLast) and destroys what is left at the end.
    __forceinline void Erase(Message_14006B760* pFirst, Message_14006B760* pLast)
    {
        if (pFirst != pLast)
        {
            Message_14006B760* pNewEnd = pFirst;
            for (; pLast != End(); ++pLast, ++pNewEnd)
                *pNewEnd = *pLast;
            sub_000000014006B760(pNewEnd, End());
            nSize = pNewEnd - pData;
        }
    }
    void sub_000000014006A9D0(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x000000014006A9D0
void MessageVector_14006A9D0::sub_000000014006A9D0(unsigned long long nNewSize)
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
        Message_14006B760* pNew = (Message_14006B760*)pfnAllocate(pAllocator, nGrown * sizeof(Message_14006B760), 16);
        Message_14006B760* pDest = pNew;
        for (Message_14006B760* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Message_14006B760(*p);
        sub_000000014006B760(pData, pData + nSize);
        if (!bNotOwned)
        {
            Message_14006B760* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Message_14006B760 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Message_14006B760();
    nSize = nNewSize;
}
