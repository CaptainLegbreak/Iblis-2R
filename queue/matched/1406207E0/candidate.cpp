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

extern const char g_0000000141662BA0[];   // 0x0000000141662BA0

// The generated protobuf message each element starts with (vtable 0x141662BA0).
struct Msg_1406207E0
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    void* field1_;                      // 0x18
    void* field2_;                      // 0x20
    void* field3_;                      // 0x28

    Msg_1406207E0()
        : pVtbl(g_0000000141662BA0), _unknown_fields_(0)
    {
        SharedCtor();
    }
    Msg_1406207E0(const Msg_1406207E0& from)
        : pVtbl(g_0000000141662BA0), _unknown_fields_(0)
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
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Msg_1406207E0& from);   // 0x00000001406D6ED0
};

// A ring slot: the message and its status.
struct Message_0000000140620BC0
{
    Msg_1406207E0 tMessage;  // 0x00
    int nStatus = 0;                    // 0x30
};
void sub_0000000140620BC0(Message_0000000140620BC0* pFirst, Message_0000000140620BC0* pLast);   // 0x0000000140620BC0
// iblis: differs the range destructor views the element as the message with its owned submessages; here it is the slot that adds the status at 0x30

struct MessageVector_1406207E0
{
    Message_0000000140620BC0* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Message_0000000140620BC0* Begin() { return pData; }
    Message_0000000140620BC0* End() { return pData + nSize; }
    // Moves [pLast, End()) down over [pFirst, pLast) and destroys what is left at the end.
    __forceinline void Erase(Message_0000000140620BC0* pFirst, Message_0000000140620BC0* pLast)
    {
        if (pFirst != pLast)
        {
            Message_0000000140620BC0* pNewEnd = pFirst;
            for (; pLast != End(); ++pLast, ++pNewEnd)
                *pNewEnd = *pLast;
            sub_0000000140620BC0(pNewEnd, End());
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x00000001406207E0
void MessageVector_1406207E0::Resize(unsigned long long nNewSize)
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
        Message_0000000140620BC0* pNew = (Message_0000000140620BC0*)pfnAllocate(pAllocator, nGrown * sizeof(Message_0000000140620BC0), 16);
        Message_0000000140620BC0* pDest = pNew;
        for (Message_0000000140620BC0* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Message_0000000140620BC0(*p);
        sub_0000000140620BC0(pData, pData + nSize);
        if (!bNotOwned)
        {
            Message_0000000140620BC0* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Message_0000000140620BC0 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Message_0000000140620BC0();
    nSize = nNewSize;
}
