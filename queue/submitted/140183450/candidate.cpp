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

extern const char g_000000014174DE68[];   // 0x000000014174DE68

// The generated protobuf message each element starts with (vtable 0x14174DE68).
struct Msg_140183450
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    void* field1_;                      // 0x18
    void* field2_;                      // 0x20
    void* field3_;                      // 0x28
    void* field4_;                      // 0x30
    bool field5_;                       // 0x38

    Msg_140183450()
        : pVtbl(g_000000014174DE68), _unknown_fields_(0)
    {
        SharedCtor();
    }
    Msg_140183450(const Msg_140183450& from)
        : pVtbl(g_000000014174DE68), _unknown_fields_(0)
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
        field5_ = false;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Msg_140183450& from);   // 0x000000014073AC00
};

// A ring slot: the message and its status.
struct Message_140183DB0
{
    Msg_140183450 tMessage;  // 0x00
    int nStatus = 0;                    // 0x40
};
void sub_0000000140183DB0(Message_140183DB0* pFirst, Message_140183DB0* pLast);   // 0x0000000140183DB0

template <class T>
__forceinline void DefaultRange_140183450(T* pFirst, T* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        new (pFirst) T();
}

struct MessageVector_140183450
{
    Message_140183DB0* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Message_140183DB0* Begin() { return pData; }
    Message_140183DB0* End() { return pData + nSize; }
    __forceinline void Erase(Message_140183DB0* pFirst, Message_140183DB0* pLast)
    {
        if (pFirst != pLast)
        {
            sub_0000000140183DB0(pFirst, pLast);
            nSize = pFirst - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x0000000140183450
void MessageVector_140183450::Resize(unsigned long long nNewSize)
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
        Message_140183DB0* pNew = (Message_140183DB0*)pfnAllocate(pAllocator, nGrown * sizeof(Message_140183DB0), 16);
        Message_140183DB0* pDest = pNew;
        for (Message_140183DB0* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Message_140183DB0(*p);
        sub_0000000140183DB0(pData, pData + nSize);
        if (!bNotOwned)
        {
            Message_140183DB0* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Message_140183DB0 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Message_140183DB0();
    nSize = nNewSize;
}
