extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct RefCounted_00000001407D2320
{
    char unk0x00[0xC4];
    volatile long nRefCount;                // 0xC4
};

struct RefPtr_00000001407D2320
{
    RefCounted_00000001407D2320* pObject;   // 0x00

    RefPtr_00000001407D2320(const RefPtr_00000001407D2320& other)
        : pObject(other.pObject)
    {
        if (pObject)
            _InterlockedExchangeAdd(&pObject->nRefCount, 1);
    }
};

struct OwnerArray_1407D23B0
{
    RefPtr_00000001407D2320* pData;         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10 (top bit is a flag)
};

void sub_00000001407D23B0(OwnerArray_1407D23B0* pArray, unsigned long long nCount);   // 0x00000001407D23B0

// Appends a reference (taking a new reference count); the value may live in the array itself.
// 0x00000001407D2320
void sub_00000001407D2320(OwnerArray_1407D23B0* pArray, const RefPtr_00000001407D2320* pValue)
{
    unsigned long long nIndex = pValue - pArray->pData;
    unsigned long long nCapacity = pArray->nCapacity & 0x7FFFFFFFFFFFFFFFull;
    if (pArray->nSize == nCapacity)
        sub_00000001407D23B0(pArray, nCapacity + 1);
    RefPtr_00000001407D2320* pSlot = &pArray->pData[pArray->nSize];
    if (nIndex < pArray->nSize)
        new (pSlot) RefPtr_00000001407D2320(pArray->pData[nIndex]);
    else
        new (pSlot) RefPtr_00000001407D2320(*pValue);
    ++pArray->nSize;
}
