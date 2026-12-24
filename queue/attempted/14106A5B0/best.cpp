#include <cstring>
#include <new>

struct IAllocator_415AEB00;
struct IAllocatorVtbl_415AEB00
{
    void* pSlots[2];
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_415AEB00* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

extern const char g_00000001416DF278[];   // 0x00000001416DF278

// The generated protobuf message of 0x1410690F0.
struct Value_1410690F0
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    void* field1_;                      // 0x18
    void* field2_;                      // 0x20

    Value_1410690F0(const Value_1410690F0& from)
        : pVtbl(g_00000001416DF278), _unknown_fields_(0)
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
    void MergeFrom(const Value_1410690F0& from);   // 0x000000014110FD20
};

extern const char g_00000001416E5810[];   // 0x00000001416E5810

// Another generated message (vtable 0x1416E5810).
struct Message_14106A5B0
{
    const void* pVtbl;                  // 0x00
    void* _unknown_fields_;             // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    void* field1_;                      // 0x18
    void* field2_;                      // 0x20

    Message_14106A5B0(const Message_14106A5B0& from)
        : pVtbl(g_00000001416E5810), _unknown_fields_(0)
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
    void MergeFrom(const Message_14106A5B0& from);   // 0x0000000141141380
};

template <class T>
inline T* CopyRange_14106A310(const T* pFirst, const T* pLast, T* pDest)
{
    const long long nOffset = (const char*)pFirst - (const char*)pDest;
    for (; (const T*)((const char*)pDest + nOffset) != pLast; ++pDest)
        new (pDest) T(*(const T*)((const char*)pDest + nOffset));
    return pDest;
}

// The callback slot of 0x14128DA80.
struct Slot_14128DA80
{
    unsigned long long nValue;
    int aStorage[8];

    Slot_14128DA80(Slot_14128DA80&& tOther) { nValue = 1; sub_000000014007FF80(&nValue, &tOther.nValue); }
};

struct ValueVector_14106A310
{
    Value_1410690F0* pData;                     // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    // Copies [pFirst, pLast) into new storage of exactly that size.
    __forceinline void Allocate(unsigned long long nCount)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
        pData = (Value_1410690F0*)pfnAllocate(pAllocator, nCount * sizeof(Value_1410690F0), 16);
        nCapacity = nCount;
        bNotOwned = 0;
    }
    __forceinline void Assign(const Value_1410690F0* pFirst, const Value_1410690F0* pLast)
    {
        const unsigned long long nCount = pLast - pFirst;
        Allocate(nCount);
        CopyRange_14106A310(pFirst, pLast, pData);
        nSize = nCount;
    }
    ValueVector_14106A310(ValueVector_14106A310&& tOther)
        : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
    {
        if (!tOther.bNotOwned)
        {
            pData = tOther.pData;
            nSize = tOther.nSize;
            nCapacity = tOther.nCapacity;
            tOther.nCapacity = 0;
            tOther.pData = nullptr;
            tOther.nSize = 0;
        }
        else
        {
            Value_1410690F0* pOther = tOther.pData;
            Assign(pOther, pOther + tOther.nSize);
        }
    }
};

struct Entry_14106A5B0
{
    Slot_14128DA80 tCallback;           // 0x00
    ValueVector_14106A310 tValues;      // 0x28
    Message_14106A5B0 tMessage;         // 0x40

    Entry_14106A5B0(Entry_14106A5B0&& tOther);
};

// 0x000000014106A5B0
Entry_14106A5B0::Entry_14106A5B0(Entry_14106A5B0&& tOther)
    : tCallback(static_cast<Slot_14128DA80&&>(tOther.tCallback)),
      tValues(static_cast<ValueVector_14106A310&&>(tOther.tValues)),
      tMessage(tOther.tMessage)
{
}
