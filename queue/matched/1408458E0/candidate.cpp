#include <new>

typedef unsigned long long size_t;

struct Object_00000001408458E0;

struct UniquePtr_00000001408458E0
{
    Object_00000001408458E0* pObject;       // 0x00

    UniquePtr_00000001408458E0(UniquePtr_00000001408458E0&& other)
        : pObject(other.pObject)
    {
        other.pObject = nullptr;
    }
};

struct Vector_0000000140845970
{
    void Reserve(unsigned long long nRequired);   // 0x0000000140845970
    UniquePtr_00000001408458E0* pData;         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10 (top bit is a flag)
};


// Appends by moving the owned pointer in; the value may live in the array itself.
// 0x00000001408458E0
void sub_00000001408458E0(Vector_0000000140845970* pArray, UniquePtr_00000001408458E0* pValue)
{
    unsigned long long nIndex = pValue - pArray->pData;
    unsigned long long nCapacity = pArray->nCapacity & 0x7FFFFFFFFFFFFFFFull;
    if (pArray->nSize == nCapacity)
        pArray->Reserve(nCapacity + 1);
    UniquePtr_00000001408458E0* pSlot = &pArray->pData[pArray->nSize];
    if (nIndex < pArray->nSize)
        new (pSlot) UniquePtr_00000001408458E0(static_cast<UniquePtr_00000001408458E0&&>(pArray->pData[nIndex]));
    else
        new (pSlot) UniquePtr_00000001408458E0(static_cast<UniquePtr_00000001408458E0&&>(*pValue));
    ++pArray->nSize;
}
