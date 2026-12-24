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

extern const char g_000000014165D558[];   // 0x000000014165D558

// The generated protobuf message each element starts with (vtable 0x14165D558).
struct Msg_1400655A0
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    void* field1_;                      // 0x18
    void* field2_;                      // 0x20

    Msg_1400655A0()
        : pVtbl(g_000000014165D558), _unknown_fields_(0)
    {
        SharedCtor();
    }
    Msg_1400655A0(const Msg_1400655A0& from)
        : pVtbl(g_000000014165D558), _unknown_fields_(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    void SharedCtor()
    {
        _cached_size_ = 0;
        field1_ = 0;
        field2_ = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Msg_1400655A0& from);   // 0x00000001406AEE40
};

// A ring slot: the message and its status.
struct Message_0000000140065FC0
{
    Msg_1400655A0 tMessage;  // 0x00
    int nStatus = 0;                    // 0x28
};
void sub_0000000140065FC0(Message_0000000140065FC0* pFirst, Message_0000000140065FC0* pLast);   // 0x0000000140065FC0

struct MessageVector_1400655A0
{
    Message_0000000140065FC0* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Message_0000000140065FC0* Begin() { return pData; }
    Message_0000000140065FC0* End() { return pData + nSize; }
    // Moves [pLast, End()) down over [pFirst, pLast) and destroys what is left at the end.
    __forceinline void Erase(Message_0000000140065FC0* pFirst, Message_0000000140065FC0* pLast)
    {
        if (pFirst != pLast)
        {
            Message_0000000140065FC0* pNewEnd = pFirst;
            for (; pLast != End(); ++pLast, ++pNewEnd)
                *pNewEnd = *pLast;
            sub_0000000140065FC0(pNewEnd, End());
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x00000001400655A0
void MessageVector_1400655A0::Resize(unsigned long long nNewSize)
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
        Message_0000000140065FC0* pNew = (Message_0000000140065FC0*)pfnAllocate(pAllocator, nGrown * sizeof(Message_0000000140065FC0), 16);
        Message_0000000140065FC0* pDest = pNew;
        for (Message_0000000140065FC0* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Message_0000000140065FC0(*p);
        sub_0000000140065FC0(pData, pData + nSize);
        if (!bNotOwned)
        {
            Message_0000000140065FC0* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Message_0000000140065FC0 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Message_0000000140065FC0();
    nSize = nNewSize;
}
