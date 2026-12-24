// Ported by tools/clone_port.py from the verified 0x0000000140064FA0 (MessageVector_1400653A0::Resize): the same code once relocations are masked.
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

extern const char g_000000014165BE20[];   // 0x000000014165BE20

// The generated protobuf message each element starts with (vtable 0x14165BE20).
struct Message_00000001406A3190
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    void* field1_;                      // 0x18
    void* field2_;                      // 0x20
    void* field3_;                      // 0x28
    void* field4_;                      // 0x30

    Message_00000001406A3190()
        : pVtbl(g_000000014165BE20), _unknown_fields_(0)
    {
        SharedCtor();
    }
    Message_00000001406A3190(const Message_00000001406A3190& from)
        : pVtbl(g_000000014165BE20), _unknown_fields_(0)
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
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Message_00000001406A3190& from);   // 0x00000001406A3190
};

// A ring slot: the message and its status.
struct Owned_1406A2690
{
    Message_00000001406A3190 tMessage;  // 0x00
    int nStatus = 0;                    // 0x38
};
void sub_0000000140065F40(Owned_1406A2690* pFirst, Owned_1406A2690* pLast);   // 0x0000000140065F40

struct MessageVector_1400653A0
{
    Owned_1406A2690* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Owned_1406A2690* Begin() { return pData; }
    Owned_1406A2690* End() { return pData + nSize; }
    // Moves [pLast, End()) down over [pFirst, pLast) and destroys what is left at the end.
    __forceinline void Erase(Owned_1406A2690* pFirst, Owned_1406A2690* pLast)
    {
        if (pFirst != pLast)
        {
            Owned_1406A2690* pNewEnd = pFirst;
            for (; pLast != End(); ++pLast, ++pNewEnd)
                *pNewEnd = *pLast;
            sub_0000000140065F40(pNewEnd, End());
            nSize = pNewEnd - pData;
        }
    }
    void sub_00000001400653A0(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x00000001400653A0
void MessageVector_1400653A0::sub_00000001400653A0(unsigned long long nNewSize)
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
        Owned_1406A2690* pNew = (Owned_1406A2690*)pfnAllocate(pAllocator, nGrown * sizeof(Owned_1406A2690), 16);
        Owned_1406A2690* pDest = pNew;
        for (Owned_1406A2690* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Owned_1406A2690(*p);
        sub_0000000140065F40(pData, pData + nSize);
        if (!bNotOwned)
        {
            Owned_1406A2690* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Owned_1406A2690 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Owned_1406A2690();
    nSize = nNewSize;
}
