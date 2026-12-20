// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_1407D7E20;

// A unique pointer: deleting it is 0x1407D7E20.
struct Owner_1407D7E20
{
    Object_1407D7E20* pObject;    // 0x00
};
void sub_00000001407D7E20(Owner_1407D7E20* pOwner);   // 0x00000001407D7E20

// An array of unique pointers: 63-bit capacity, top bit set while the storage is not the array's own.
struct OwnerArray_1407D8D40
{
    Owner_1407D7E20* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

// Makes room for at least nCount pointers, growing by half again: the pointers move to new storage, the old slots
// are destroyed and the old storage freed when the array owned it.
// 0x00000001407D8D40
void sub_00000001407D8D40(OwnerArray_1407D8D40* pArray, unsigned long long nCount)
{
    if (nCount > pArray->nCapacity)
    {
        unsigned long long nNewCapacity = pArray->nCapacity + (pArray->nCapacity >> 1);
        if (nNewCapacity < nCount)
            nNewCapacity = nCount;
        pArray->nCapacity = nNewCapacity;
        Owner_1407D7E20* pNew = (Owner_1407D7E20*)sub_0000000140BB4BD0()->Allocate(nNewCapacity * 8, 16);
        Owner_1407D7E20* pTo = pNew;
        for (Owner_1407D7E20* pFrom = pArray->pData, *pEnd = pArray->pData + pArray->nSize; pFrom != pEnd; ++pFrom, ++pTo)
        {
            Object_1407D7E20* pObject = pFrom->pObject;
            pFrom->pObject = nullptr;
            pTo->pObject = pObject;
        }
        Owner_1407D7E20* pEnd = pArray->pData + pArray->nSize;
        for (Owner_1407D7E20* p = pArray->pData; p != pEnd; ++p)
            sub_00000001407D7E20(p);
        if (!pArray->bNotOwned)
        {
            Owner_1407D7E20* pOld = pArray->pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pArray->pData = pNew;
        pArray->bNotOwned = 0;
    }
}
