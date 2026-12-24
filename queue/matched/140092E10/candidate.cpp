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

extern const char g_000000014165F5D0[];   // 0x000000014165F5D0

// The generated protobuf message each element starts with (vtable 0x14165F5D0).
struct Msg_140092E10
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

    Msg_140092E10()
        : pVtbl(g_000000014165F5D0), _unknown_fields_(0)
    {
        SharedCtor();
    }
    Msg_140092E10(const Msg_140092E10& from)
        : pVtbl(g_000000014165F5D0), _unknown_fields_(0)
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
    void MergeFrom(const Msg_140092E10& from);   // 0x00000001406BCB00
};

// A ring slot: the message and its status.
struct Message_1406BC090
{
    Msg_140092E10 tMessage;  // 0x00
    int nStatus;                        // 0x40
};
void sub_00000001406BC090(Message_1406BC090* pMessage);   // 0x00000001406BC090

// Destroys [pFirst, pLast) one element at a time (inlined).
inline void DestroyRange_140092E10(Message_1406BC090* pFirst, Message_1406BC090* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001406BC090(pFirst);
}

template <class T>
__forceinline void DefaultRange_140092E10(T* pFirst, T* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        new (pFirst) T();
}

struct MessageVector_140092E10
{
    Message_1406BC090* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Message_1406BC090* Begin() { return pData; }
    Message_1406BC090* End() { return pData + nSize; }
    __forceinline void Erase(Message_1406BC090* pFirst, Message_1406BC090* pLast)
    {
        if (pFirst != pLast)
        {
            DestroyRange_140092E10(pFirst, pLast);
            nSize = pFirst - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x0000000140092E10
void MessageVector_140092E10::Resize(unsigned long long nNewSize)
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
        Message_1406BC090* pNew = (Message_1406BC090*)pfnAllocate(pAllocator, nGrown * sizeof(Message_1406BC090), 16);
        Message_1406BC090* pDest = pNew;
        for (Message_1406BC090* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Message_1406BC090(*p);
        DestroyRange_140092E10(pData, pData + nSize);
        if (!bNotOwned)
        {
            Message_1406BC090* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Message_1406BC090 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Message_1406BC090();
    nSize = nNewSize;
}
