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

extern const char g_000000014174A140[];   // 0x000000014174A140

// The generated protobuf message each element starts with (vtable 0x14174A140).
struct Msg_14006ABD0
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    void* field1_;                      // 0x18
    void* field2_;                      // 0x20

    Msg_14006ABD0()
        : pVtbl(g_000000014174A140), _unknown_fields_(0)
    {
        SharedCtor();
    }
    Msg_14006ABD0(const Msg_14006ABD0& from)
        : pVtbl(g_000000014174A140), _unknown_fields_(0)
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
    void MergeFrom(const Msg_14006ABD0& from);   // 0x000000014071EB40
};

// A ring slot: the message and its status.
struct Message_000000014006B7E0
{
    Msg_14006ABD0 tMessage;  // 0x00
    int nStatus;                        // 0x28
};
void sub_000000014006B7E0(Message_000000014006B7E0* pFirst, Message_000000014006B7E0* pLast);   // 0x000000014006B7E0

template <class T>
__forceinline void DefaultRange_14006ABD0(T* pFirst, T* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        new (pFirst) T();
}
template <class T>
__forceinline T* CopyRange_14006ABD0(const T* pFirst, const T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) T(*pFirst);
    return pDest;
}

template <class T>
__forceinline void DefaultN_14006ABD0(T* pFirst, unsigned long long n)
{
    for (T* pLast = pFirst + n; pFirst != pLast; ++pFirst)
        new (pFirst) T();
}
template <class T>
__forceinline void DefaultRangeR_14006ABD0(T* const& rFirst, T* const& rLast)
{
    for (T* p = rFirst; p != rLast; ++p)
        new (p) T();
}
struct Iter_14006ABD0
{
    Message_000000014006B7E0* p;
    Message_000000014006B7E0& operator*() const { return *p; }
    Iter_14006ABD0& operator++() { ++p; return *this; }
    bool operator!=(const Iter_14006ABD0& o) const { return p != o.p; }
};
inline void DefaultIter_14006ABD0(Iter_14006ABD0 tFirst, Iter_14006ABD0 tLast)
{
    for (; tFirst != tLast; ++tFirst)
        new (tFirst.p) Message_000000014006B7E0();
}

struct MessageVector_14006ABD0
{
    Message_000000014006B7E0* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Message_000000014006B7E0* Begin() { return pData; }
    Message_000000014006B7E0* End() { return pData + nSize; }
    __forceinline void Erase(Message_000000014006B7E0* pFirst, Message_000000014006B7E0* pLast)
    {
        if (pFirst != pLast)
        {
            sub_000000014006B7E0(pFirst, pLast);
            nSize = pFirst - pData;
        }
    }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nGrown = (nCapacity >> 1) + nCapacity;
            if (nGrown < nRequired)
                nGrown = nRequired;
            nCapacity = nGrown;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
                (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
            Message_000000014006B7E0* pNew = (Message_000000014006B7E0*)pfnAllocate(pAllocator, nGrown * sizeof(Message_000000014006B7E0), 16);
            Message_000000014006B7E0* pDest = pNew;
            for (Message_000000014006B7E0* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
                new (pDest) Message_000000014006B7E0(*p);
            sub_000000014006B7E0(pData, pData + nSize);
            if (!bNotOwned)
            {
                Message_000000014006B7E0* pOld = pData;
                sub_0000000140BB4BD0()->Free(pOld);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x000000014006ABD0
void MessageVector_14006ABD0::Resize(unsigned long long nNewSize)
{
    if (nNewSize < nSize)
    {
        Erase(Begin() + nNewSize, End());
        return;
    }
    if (nNewSize <= nSize)
        return;
        Reserve(nNewSize);
    Message_000000014006B7E0* pBase = pData;
    DefaultRange_14006ABD0(pBase + nSize, pBase + nNewSize);
    nSize = nNewSize;
}
