// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_140766D00;

// A unique pointer: deleting it is 0x140766D00.
struct Owner_140766D00
{
    Object_140766D00* pObject;    // 0x00
};
void sub_0000000140766D00(Owner_140766D00* pOwner);   // 0x0000000140766D00

// An array of unique pointers: 63-bit capacity, top bit set while the storage is not the array's own.
struct OwnerArray_140767C20
{
    Owner_140766D00* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

// Makes room for at least nCount pointers, growing by half again: the pointers move to new storage, the old slots
// are destroyed and the old storage freed when the array owned it.
// 0x0000000140767C20
void sub_0000000140767C20(OwnerArray_140767C20* pArray, unsigned long long nCount)
{
    if (nCount > pArray->nCapacity)
    {
        unsigned long long nNewCapacity = pArray->nCapacity + (pArray->nCapacity >> 1);
        if (nNewCapacity < nCount)
            nNewCapacity = nCount;
        pArray->nCapacity = nNewCapacity;
        Owner_140766D00* pNew = (Owner_140766D00*)sub_0000000140B3AC60()->Allocate(nNewCapacity * 8, 16);
        Owner_140766D00* pTo = pNew;
        for (Owner_140766D00* pFrom = pArray->pData, *pEnd = pArray->pData + pArray->nSize; pFrom != pEnd; ++pFrom, ++pTo)
        {
            Object_140766D00* pObject = pFrom->pObject;
            pFrom->pObject = nullptr;
            pTo->pObject = pObject;
        }
        Owner_140766D00* pEnd = pArray->pData + pArray->nSize;
        for (Owner_140766D00* p = pArray->pData; p != pEnd; ++p)
            sub_0000000140766D00(p);
        if (!pArray->bNotOwned)
        {
            Owner_140766D00* pOld = pArray->pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pArray->pData = pNew;
        pArray->bNotOwned = 0;
    }
}
