extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct RefCounted_000000014057B250
{
    char unk0x00[0xC4];
    volatile long nRefCount;                // 0xC4
};

struct RefPtr_000000014057B250
{
    RefCounted_000000014057B250* pObject;   // 0x00

    RefPtr_000000014057B250(const RefPtr_000000014057B250& other)
        : pObject(other.pObject)
    {
        if (pObject)
            _InterlockedExchangeAdd(&pObject->nRefCount, 1);
    }
};

struct RefArray_000000014057B250
{
    RefPtr_000000014057B250* pData;         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10 (top bit is a flag)
};

void sub_000000014057E3E0(RefArray_000000014057B250* pArray, unsigned long long nCapacity);   // 0x000000014057E3E0

// Appends a reference (taking a new reference count); the value may live in the array itself.
// 0x000000014057B250
void sub_000000014057B250(RefArray_000000014057B250* pArray, const RefPtr_000000014057B250* pValue)
{
    unsigned long long nIndex = pValue - pArray->pData;
    unsigned long long nCapacity = pArray->nCapacity & 0x7FFFFFFFFFFFFFFFull;
    if (pArray->nSize == nCapacity)
        sub_000000014057E3E0(pArray, nCapacity + 1);
    RefPtr_000000014057B250* pSlot = &pArray->pData[pArray->nSize];
    if (nIndex < pArray->nSize)
        new (pSlot) RefPtr_000000014057B250(pArray->pData[nIndex]);
    else
        new (pSlot) RefPtr_000000014057B250(*pValue);
    ++pArray->nSize;
}
