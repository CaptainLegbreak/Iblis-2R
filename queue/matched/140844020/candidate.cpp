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

struct Object_140844020;
struct Owner_140844020 { Object_140844020* pObject; };
void sub_000000014084CCB0(Object_140844020* pObject);   // 0x000000014084CCB0
// iblis: differs calls the helper with the object pointer, so it takes a pointer while the other declarations take no arguments

struct OwnerArray_140844020
{
    Owner_140844020* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
};

// 0x0000000140844020
void sub_0000000140844020(OwnerArray_140844020* pArray, unsigned long long nCount)
{
    if (nCount > pArray->nCapacity)
    {
        unsigned long long nNewCapacity = pArray->nCapacity + (pArray->nCapacity >> 1);
        if (nNewCapacity < nCount)
            nNewCapacity = nCount;
        pArray->nCapacity = nNewCapacity;
        Owner_140844020* pNew = (Owner_140844020*)sub_0000000140BB4BD0()->Allocate(nNewCapacity * 8, 16);
        Owner_140844020* pTo = pNew;
        for (Owner_140844020* pFrom = pArray->pData, *pEnd = pArray->pData + pArray->nSize; pFrom != pEnd; ++pFrom, ++pTo)
        {
            Object_140844020* pObject = pFrom->pObject;
            pTo->pObject = pObject;
            pFrom->pObject = nullptr;
        }
        Owner_140844020* pEnd = pArray->pData + pArray->nSize;
        for (Owner_140844020* p = pArray->pData; p != pEnd; ++p)
        {
            if (p->pObject)
                sub_000000014084CCB0(p->pObject);
        }
        if (!pArray->bNotOwned)
        {
            Owner_140844020* pOld = pArray->pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pArray->pData = pNew;
        pArray->bNotOwned = 0;
    }
}
