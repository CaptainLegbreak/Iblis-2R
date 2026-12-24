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

struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;          // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

// protobuf's GetEmptyString: makes sure the shared empty string exists and returns it.
inline ProtoString_14132B2C0* GetEmptyString_1406491F0()
{
    ::google::protobuf::internal::GetEmptyString();
    return g_0000000141CFBD30;
}

extern const char g_0000000141662E30[];   // 0x0000000141662E30

// The generated protobuf message each element starts with (vtable 0x141662E30).
struct Msg_1406491F0
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    ProtoString_14132B2C0* field1_;                // 0x18
    ProtoString_14132B2C0* field2_;                // 0x20
    void* field3_;                      // 0x28
    void* field4_;                      // 0x30

    Msg_1406491F0()
        : pVtbl(g_0000000141662E30), _unknown_fields_(0)
    {
        SharedCtor();
    }
    Msg_1406491F0(const Msg_1406491F0& from)
        : pVtbl(g_0000000141662E30), _unknown_fields_(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    void SharedCtor()
    {
        ProtoString_14132B2C0* pEmpty = GetEmptyString_1406491F0();
        _cached_size_ = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
        field1_ = pEmpty;
        field2_ = pEmpty;
        field3_ = 0;
        field4_ = 0;
    }
    void MergeFrom(const Msg_1406491F0& from);   // 0x00000001406D86C0
};

// A ring slot: the message and its status.
struct Message_1406D7C00
{
    Msg_1406491F0 tMessage;  // 0x00
    int nStatus = 0;                    // 0x38
};
void sub_00000001406D7C00(Message_1406D7C00* pMessage);   // 0x00000001406D7C00

// Destroys [pFirst, pLast) one element at a time (inlined).
inline void DestroyRange_1406491F0(Message_1406D7C00* pFirst, Message_1406D7C00* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001406D7C00(pFirst);
}

struct MessageVector_1406491F0
{
    Message_1406D7C00* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Message_1406D7C00* Begin() { return pData; }
    Message_1406D7C00* End() { return pData + nSize; }
    // Moves [pLast, End()) down over [pFirst, pLast) and destroys what is left at the end.
    __forceinline void Erase(Message_1406D7C00* pFirst, Message_1406D7C00* pLast)
    {
        if (pFirst != pLast)
        {
            Message_1406D7C00* pNewEnd = pFirst;
            for (; pLast != End(); ++pLast, ++pNewEnd)
                *pNewEnd = *pLast;
            DestroyRange_1406491F0(pNewEnd, End());
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x00000001406491F0
void MessageVector_1406491F0::Resize(unsigned long long nNewSize)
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
        Message_1406D7C00* pNew = (Message_1406D7C00*)pfnAllocate(pAllocator, nGrown * sizeof(Message_1406D7C00), 16);
        Message_1406D7C00* pDest = pNew;
        for (Message_1406D7C00* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Message_1406D7C00(*p);
        DestroyRange_1406491F0(pData, pData + nSize);
        if (!bNotOwned)
        {
            Message_1406D7C00* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Message_1406D7C00 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Message_1406D7C00();
    nSize = nNewSize;
}
