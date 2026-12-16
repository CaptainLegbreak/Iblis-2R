extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct RefCounted_0000000140843490
{
    char unk0x00[0xC4];
    volatile long nRefCount;                // 0xC4
};

struct RefPtr_0000000140843490
{
    RefCounted_0000000140843490* pObject;   // 0x00

    RefPtr_0000000140843490(const RefPtr_0000000140843490& other)
        : pObject(other.pObject)
    {
        if (pObject)
            _InterlockedExchangeAdd(&pObject->nRefCount, 1);
    }
};

struct RefArray_0000000140843490
{
    RefPtr_0000000140843490* pData;         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10 (top bit is a flag)
};

void sub_0000000140843520(RefArray_0000000140843490* pArray, unsigned long long nCapacity);   // 0x0000000140843520

// Appends a reference (taking a new reference count); the value may live in the array itself.
// 0x0000000140843490
void sub_0000000140843490(RefArray_0000000140843490* pArray, const RefPtr_0000000140843490* pValue)
{
    unsigned long long nIndex = pValue - pArray->pData;
    unsigned long long nCapacity = pArray->nCapacity & 0x7FFFFFFFFFFFFFFFull;
    if (pArray->nSize == nCapacity)
        sub_0000000140843520(pArray, nCapacity + 1);
    RefPtr_0000000140843490* pSlot = &pArray->pData[pArray->nSize];
    if (nIndex < pArray->nSize)
        new (pSlot) RefPtr_0000000140843490(pArray->pData[nIndex]);
    else
        new (pSlot) RefPtr_0000000140843490(*pValue);
    ++pArray->nSize;
}
