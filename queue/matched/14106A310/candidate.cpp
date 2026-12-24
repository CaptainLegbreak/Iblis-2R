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

extern void* g_00000001416DF278[];   // 0x00000001416DF278

// The generated protobuf message of 0x1410690F0.
struct Value_1410690F0
{
    void** pVtbl;                        // 0x00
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

template <class T>
inline T* CopyRange_14106A310(const T* pFirst, const T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        new (pDest) T(*pFirst);
    return pDest;
}

struct ValueSpan_14106A310
{
    const Value_1410690F0* pData;
    unsigned long long nCount;
};

struct ValueVector_14106A310
{
    Value_1410690F0* pData;                     // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    // Copies [pFirst, pLast) into new storage of exactly that size.
    void Assign(const Value_1410690F0* pFirst, const Value_1410690F0* pLast)
    {
        unsigned long long nCount = pLast - pFirst;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
        pData = (Value_1410690F0*)pfnAllocate(pAllocator, nCount * sizeof(Value_1410690F0), 16);
        nCapacity = nCount;
        bNotOwned = 0;
        Value_1410690F0* pDest = pData;
        CopyRange_14106A310(pFirst, pLast, pDest);
        nSize = nCount;
    }

    ValueVector_14106A310(const ValueSpan_14106A310& tValues);
};

// Copies the messages of the span into new storage of exactly that size.
// 0x000000014106A310
ValueVector_14106A310::ValueVector_14106A310(const ValueSpan_14106A310& tValues)
    : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
{
    Assign(tValues.pData, tValues.pData + tValues.nCount);
}
