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

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;          // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

// protobuf's GetEmptyString: makes sure the shared empty string exists and returns it.
inline ProtoString_1413B9650* GetEmptyString_1406B89A0()
{
    ::google::protobuf::internal::GetEmptyString();
    return g_0000000141DEAF58;
}

extern const char g_000000014174F9E8[];   // 0x000000014174F9E8

// The generated protobuf message each element starts with (vtable 0x14174F9E8).
struct Msg_1406B89A0
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    ProtoString_1413B9650* field1_;                // 0x18
    ProtoString_1413B9650* field2_;                // 0x20
    void* field3_;                      // 0x28
    void* field4_;                      // 0x30

    Msg_1406B89A0()
        : pVtbl(g_000000014174F9E8), _unknown_fields_(0)
    {
        SharedCtor();
    }
    Msg_1406B89A0(const Msg_1406B89A0& from)
        : pVtbl(g_000000014174F9E8), _unknown_fields_(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    void SharedCtor()
    {
        ProtoString_1413B9650* pEmpty = GetEmptyString_1406B89A0();
        _cached_size_ = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
        field1_ = pEmpty;
        field2_ = pEmpty;
        field3_ = 0;
        field4_ = 0;
    }
    void MergeFrom(const Msg_1406B89A0& from);   // 0x00000001407483C0
};

// A ring slot: the message and its status.
struct Message_140747900
{
    Msg_1406B89A0 tMessage;  // 0x00
    int nStatus = 0;                    // 0x38
};
void sub_0000000140747900(Message_140747900* pMessage);   // 0x0000000140747900

// Destroys [pFirst, pLast) one element at a time (inlined).
inline void DestroyRange_1406B89A0(Message_140747900* pFirst, Message_140747900* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140747900(pFirst);
}

struct MessageVector_1406B89A0
{
    Message_140747900* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Message_140747900* Begin() { return pData; }
    Message_140747900* End() { return pData + nSize; }
    // Moves [pLast, End()) down over [pFirst, pLast) and destroys what is left at the end.
    __forceinline void Erase(Message_140747900* pFirst, Message_140747900* pLast)
    {
        if (pFirst != pLast)
        {
            Message_140747900* pNewEnd = pFirst;
            for (; pLast != End(); ++pLast, ++pNewEnd)
                *pNewEnd = *pLast;
            DestroyRange_1406B89A0(pNewEnd, End());
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x00000001406B89A0
void MessageVector_1406B89A0::Resize(unsigned long long nNewSize)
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
        Message_140747900* pNew = (Message_140747900*)pfnAllocate(pAllocator, nGrown * sizeof(Message_140747900), 16);
        Message_140747900* pDest = pNew;
        for (Message_140747900* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Message_140747900(*p);
        DestroyRange_1406B89A0(pData, pData + nSize);
        if (!bNotOwned)
        {
            Message_140747900* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Message_140747900 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Message_140747900();
    nSize = nNewSize;
}
