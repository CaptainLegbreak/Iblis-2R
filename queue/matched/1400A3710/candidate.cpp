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

extern const char g_000000014174C1A0[];   // 0x000000014174C1A0

// The generated protobuf message each element starts with (vtable 0x14174C1A0).
struct Msg_1400A3710
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    void* field1_;                      // 0x18
    void* field2_;                      // 0x20
    void* field3_;                      // 0x28
    void* field4_;                      // 0x30
    void* field5_;                      // 0x38

    Msg_1400A3710()
        : pVtbl(g_000000014174C1A0), _unknown_fields_(0)
    {
        SharedCtor();
    }
    Msg_1400A3710(const Msg_1400A3710& from)
        : pVtbl(g_000000014174C1A0), _unknown_fields_(0)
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
        field5_ = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Msg_1400A3710& from);   // 0x000000014072C800
};

// A ring slot: the message and its status.
struct Message_14072BD90
{
    Msg_1400A3710 tMessage;  // 0x00
    int nStatus;                        // 0x40
};
void sub_000000014072BD90(Message_14072BD90* pMessage);   // 0x000000014072BD90

// Destroys [pFirst, pLast) one element at a time (inlined).
inline void DestroyRange_1400A3710(Message_14072BD90* pFirst, Message_14072BD90* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_000000014072BD90(pFirst);
}

template <class T>
__forceinline void DefaultRange_1400A3710(T* pFirst, T* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        new (pFirst) T();
}

struct MessageVector_1400A3710
{
    Message_14072BD90* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Message_14072BD90* Begin() { return pData; }
    Message_14072BD90* End() { return pData + nSize; }
    __forceinline void Erase(Message_14072BD90* pFirst, Message_14072BD90* pLast)
    {
        if (pFirst != pLast)
        {
            DestroyRange_1400A3710(pFirst, pLast);
            nSize = pFirst - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x00000001400A3710
void MessageVector_1400A3710::Resize(unsigned long long nNewSize)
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
        Message_14072BD90* pNew = (Message_14072BD90*)pfnAllocate(pAllocator, nGrown * sizeof(Message_14072BD90), 16);
        Message_14072BD90* pDest = pNew;
        for (Message_14072BD90* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Message_14072BD90(*p);
        DestroyRange_1400A3710(pData, pData + nSize);
        if (!bNotOwned)
        {
            Message_14072BD90* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Message_14072BD90 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Message_14072BD90();
    nSize = nNewSize;
}
