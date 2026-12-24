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

extern const char g_0000000141661590[];   // 0x0000000141661590

// The generated protobuf message each element starts with (vtable 0x141661590).
struct Msg_14014E6F0
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    void* field1_;                      // 0x18
    void* field2_;                      // 0x20
    void* field3_;                      // 0x28
    void* field4_;                      // 0x30

    Msg_14014E6F0()
        : pVtbl(g_0000000141661590), _unknown_fields_(0)
    {
        SharedCtor();
    }
    Msg_14014E6F0(const Msg_14014E6F0& from)
        : pVtbl(g_0000000141661590), _unknown_fields_(0)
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
    void MergeFrom(const Msg_14014E6F0& from);   // 0x00000001406CC180
};

// A ring slot: the message and its status.
struct Message_14014F310
{
    Msg_14014E6F0 tMessage;  // 0x00
    int nStatus = 0;                    // 0x38
};
void sub_000000014014F310(Message_14014F310* pFirst, Message_14014F310* pLast);   // 0x000000014014F310

struct MessageVector_14014E6F0
{
    Message_14014F310* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Message_14014F310* Begin() { return pData; }
    Message_14014F310* End() { return pData + nSize; }
    // Moves [pLast, End()) down over [pFirst, pLast) and destroys what is left at the end.
    __forceinline void Erase(Message_14014F310* pFirst, Message_14014F310* pLast)
    {
        if (pFirst != pLast)
        {
            Message_14014F310* pNewEnd = pFirst;
            for (; pLast != End(); ++pLast, ++pNewEnd)
                *pNewEnd = *pLast;
            sub_000000014014F310(pNewEnd, End());
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x000000014014E6F0
void MessageVector_14014E6F0::Resize(unsigned long long nNewSize)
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
        Message_14014F310* pNew = (Message_14014F310*)pfnAllocate(pAllocator, nGrown * sizeof(Message_14014F310), 16);
        Message_14014F310* pDest = pNew;
        for (Message_14014F310* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Message_14014F310(*p);
        sub_000000014014F310(pData, pData + nSize);
        if (!bNotOwned)
        {
            Message_14014F310* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Message_14014F310 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Message_14014F310();
    nSize = nNewSize;
}
