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
inline ProtoString_1413B9650* GetEmptyString_140104940()
{
    ::google::protobuf::internal::GetEmptyString();
    return g_0000000141DEAF58;
}

extern const char g_000000014174CF38[];   // 0x000000014174CF38

// The generated protobuf message each element starts with (vtable 0x14174CF38).
struct Msg_140104940
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    void* field1_;                      // 0x18
    ProtoString_1413B9650* field2_;                // 0x20
    void* field3_;                      // 0x28
    int field4_;                        // 0x30

    Msg_140104940()
        : pVtbl(g_000000014174CF38), _unknown_fields_(0)
    {
        SharedCtor();
    }
    Msg_140104940(const Msg_140104940& from)
        : pVtbl(g_000000014174CF38), _unknown_fields_(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    void SharedCtor()
    {
        ProtoString_1413B9650* pEmpty = GetEmptyString_140104940();
        _cached_size_ = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
        field2_ = pEmpty;
        field1_ = 0;
        field4_ = 0;
        field3_ = 0;
    }
    void MergeFrom(const Msg_140104940& from);   // 0x00000001407329D0
};

// A ring slot: the message and its status.
struct Message_140732010
{
    Msg_140104940 tMessage;  // 0x00
    int nStatus = 0;                    // 0x38
};
void sub_0000000140732010(Message_140732010* pMessage);   // 0x0000000140732010

// Destroys [pFirst, pLast) one element at a time (inlined).
inline void DestroyRange_140104940(Message_140732010* pFirst, Message_140732010* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140732010(pFirst);
}

struct MessageVector_140104940
{
    Message_140732010* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Message_140732010* Begin() { return pData; }
    Message_140732010* End() { return pData + nSize; }
    // Moves [pLast, End()) down over [pFirst, pLast) and destroys what is left at the end.
    __forceinline void Erase(Message_140732010* pFirst, Message_140732010* pLast)
    {
        if (pFirst != pLast)
        {
            Message_140732010* pNewEnd = pFirst;
            for (; pLast != End(); ++pLast, ++pNewEnd)
                *pNewEnd = *pLast;
            DestroyRange_140104940(pNewEnd, End());
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x0000000140104940
void MessageVector_140104940::Resize(unsigned long long nNewSize)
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
        Message_140732010* pNew = (Message_140732010*)pfnAllocate(pAllocator, nGrown * sizeof(Message_140732010), 16);
        Message_140732010* pDest = pNew;
        for (Message_140732010* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Message_140732010(*p);
        DestroyRange_140104940(pData, pData + nSize);
        if (!bNotOwned)
        {
            Message_140732010* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Message_140732010 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Message_140732010();
    nSize = nNewSize;
}
