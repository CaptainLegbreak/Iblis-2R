typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct Object_00000001408B6D60;

struct UniquePtr_00000001408B6D60
{
    Object_00000001408B6D60* pObject;       // 0x00

    UniquePtr_00000001408B6D60(UniquePtr_00000001408B6D60&& other)
        : pObject(other.pObject)
    {
        other.pObject = nullptr;
    }
};

struct RefArray_00000001408B6D60
{
    UniquePtr_00000001408B6D60* pData;         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10 (top bit is a flag)
};

void sub_00000001408B6DF0(RefArray_00000001408B6D60* pArray, unsigned long long nCapacity);   // 0x00000001408B6DF0

// Appends by moving the owned pointer in; the value may live in the array itself.
// 0x00000001408B6D60
void sub_00000001408B6D60(RefArray_00000001408B6D60* pArray, UniquePtr_00000001408B6D60* pValue)
{
    unsigned long long nIndex = pValue - pArray->pData;
    unsigned long long nCapacity = pArray->nCapacity & 0x7FFFFFFFFFFFFFFFull;
    if (pArray->nSize == nCapacity)
        sub_00000001408B6DF0(pArray, nCapacity + 1);
    UniquePtr_00000001408B6D60* pSlot = &pArray->pData[pArray->nSize];
    if (nIndex < pArray->nSize)
        new (pSlot) UniquePtr_00000001408B6D60(static_cast<UniquePtr_00000001408B6D60&&>(pArray->pData[nIndex]));
    else
        new (pSlot) UniquePtr_00000001408B6D60(static_cast<UniquePtr_00000001408B6D60&&>(*pValue));
    ++pArray->nSize;
}
