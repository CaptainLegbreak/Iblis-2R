// 0x0000000140C94090  resize of a vector of game quest update messages (protobuf, element 0x68 bytes)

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

extern const char g_00000001417A68D0[];   // 0x00000001417A68D0

// protobuf's RepeatedPtrFieldBase.
struct RepeatedPtrField_140C94090
{
    void** elements_;                   // 0x00
    int current_size_;                  // 0x08
    int allocated_size_;                // 0x0C
    int total_size_;                    // 0x10

    RepeatedPtrField_140C94090()
        : elements_(0), current_size_(0), allocated_size_(0), total_size_(0)
    {
    }
};

// The generated protobuf message each element starts with (vtable 0x1417A68D0).
struct Message_0000000140D7A950
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    void* field1_;                      // 0x18
    void* field2_;                      // 0x20
    RepeatedPtrField_140C94090 field3_; // 0x28
    void* field4_;                      // 0x40
    void* field5_;                      // 0x48
    void* field6_;                      // 0x50
    void* field7_;                      // 0x58

    Message_0000000140D7A950()
        : pVtbl(g_00000001417A68D0), _unknown_fields_(0)
    {
        SharedCtor();
    }
    Message_0000000140D7A950(const Message_0000000140D7A950& from)
        : pVtbl(g_00000001417A68D0), _unknown_fields_(0)
    {
        SharedCtor();
        MergeFrom(from);
    }
    void SharedCtor()
    {
        _cached_size_ = 0;
        field1_ = 0;
        field2_ = 0;
        field4_ = 0;
        field5_ = 0;
        field6_ = 0;
        field7_ = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Message_0000000140D7A950& from);   // 0x0000000140D7A950
};

// A ring slot: the message and its status.
struct Message_140D798E0
{
    Message_0000000140D7A950 tMessage;  // 0x00
    int nStatus = 0;                    // 0x60
};
void sub_0000000140D798E0(Message_140D798E0* pMessage);   // 0x0000000140D798E0

// Destroys [pFirst, pLast) one element at a time (inlined).
inline void DestroyRange_140C94090(Message_140D798E0* pFirst, Message_140D798E0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140D798E0(pFirst);
}

struct MessageVector_140C94090
{
    Message_140D798E0* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Message_140D798E0* Begin() { return pData; }
    Message_140D798E0* End() { return pData + nSize; }
    // Moves [pLast, End()) down over [pFirst, pLast) and destroys what is left at the end.
    __forceinline void Erase(Message_140D798E0* pFirst, Message_140D798E0* pLast)
    {
        if (pFirst != pLast)
        {
            Message_140D798E0* pNewEnd = pFirst;
            for (; pLast != End(); ++pLast, ++pNewEnd)
                *pNewEnd = *pLast;
            DestroyRange_140C94090(pNewEnd, End());
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x0000000140C94090
void MessageVector_140C94090::Resize(unsigned long long nNewSize)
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
        Message_140D798E0* pNew = (Message_140D798E0*)pfnAllocate(pAllocator, nGrown * sizeof(Message_140D798E0), 16);
        Message_140D798E0* pDest = pNew;
        for (Message_140D798E0* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Message_140D798E0(*p);
        DestroyRange_140C94090(pData, pData + nSize);
        if (!bNotOwned)
        {
            Message_140D798E0* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Message_140D798E0 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Message_140D798E0();
    nSize = nNewSize;
}
