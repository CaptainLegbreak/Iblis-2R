#include <new>
#include <utility>
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Owner_140B49350;
void sub_0000000140B49350(Owner_140B49350* pOwner, unsigned int nTables); // 0x0000000140B49350

struct Entry_140B491A0
{
    char unk0x00[0x30];
    Entry_140B491A0(Entry_140B491A0&& other); // 0x140B49610
};

struct Array_140B491A0
{
    IAllocator* pAllocator;
    Entry_140B491A0* pData;
    unsigned int nSize;
    unsigned int nCapacity;
};

// 0x140B491A0
void sub_0000000140B491A0(Array_140B491A0* pArray, unsigned int nCount)
{
    if (nCount <= pArray->nCapacity)
        return;
    unsigned int nNew = pArray->nCapacity + (pArray->nCapacity >> 1);
    if (nCount > nNew)
        nNew = nCount;
    if (nNew < 8)
        nNew = 8;
    Entry_140B491A0* pData = static_cast<Entry_140B491A0*>(pArray->pAllocator->Allocate(nNew * sizeof(Entry_140B491A0), 8));
    Entry_140B491A0* pSource = pArray->pData;
    Entry_140B491A0* pEnd = pData + pArray->nSize;
    for (Entry_140B491A0* pDest = pData; pDest < pEnd; ++pDest, ++pSource)
        new (pDest) Entry_140B491A0(std::move(*pSource));
    sub_0000000140B49350(reinterpret_cast<Owner_140B49350*>(pArray->pData), pArray->nSize);
    pArray->pAllocator->Free(pArray->pData);
    pArray->pData = pData;
    pArray->nCapacity = nNew;
}
