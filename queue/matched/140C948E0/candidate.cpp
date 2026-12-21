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

extern const char g_00000001417A5818[];   // 0x00000001417A5818

// The generated protobuf message each element starts with (vtable 0x1417A5818).
struct Msg_140C948E0
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    void* field1_;                      // 0x18
    void* field2_;                      // 0x20

    Msg_140C948E0()
        : pVtbl(g_00000001417A5818), _unknown_fields_(0)
    {
        SharedCtor();
    }
    Msg_140C948E0(const Msg_140C948E0& from)
        : pVtbl(g_00000001417A5818), _unknown_fields_(0)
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
    void MergeFrom(const Msg_140C948E0& from);   // 0x0000000140D74250
};

// A ring slot: the message and its status.
struct Element_140C83EB0
{
    Msg_140C948E0 tMessage;  // 0x00
    int nStatus = 0;                    // 0x28
};
void sub_0000000140C95810(Element_140C83EB0* pFirst, Element_140C83EB0* pLast);   // 0x0000000140C95810

struct MessageVector_140C948E0
{
    Element_140C83EB0* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Element_140C83EB0* Begin() { return pData; }
    Element_140C83EB0* End() { return pData + nSize; }
    // Moves [pLast, End()) down over [pFirst, pLast) and destroys what is left at the end.
    __forceinline void Erase(Element_140C83EB0* pFirst, Element_140C83EB0* pLast)
    {
        if (pFirst != pLast)
        {
            Element_140C83EB0* pNewEnd = pFirst;
            for (; pLast != End(); ++pLast, ++pNewEnd)
                *pNewEnd = *pLast;
            sub_0000000140C95810(pNewEnd, End());
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x0000000140C948E0
void MessageVector_140C948E0::Resize(unsigned long long nNewSize)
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
        Element_140C83EB0* pNew = (Element_140C83EB0*)pfnAllocate(pAllocator, nGrown * sizeof(Element_140C83EB0), 16);
        Element_140C83EB0* pDest = pNew;
        for (Element_140C83EB0* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Element_140C83EB0(*p);
        sub_0000000140C95810(pData, pData + nSize);
        if (!bNotOwned)
        {
            Element_140C83EB0* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Element_140C83EB0 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Element_140C83EB0();
    nSize = nNewSize;
}
