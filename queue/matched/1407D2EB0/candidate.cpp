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

struct Object_1407D2EB0;
struct Owner_1407D2EB0 { Object_1407D2EB0* pObject; };
void sub_00000001407DBB70(Object_1407D2EB0* pObject);   // 0x00000001407DBB70
// iblis: differs calls the helper with the object pointer, so it takes a pointer while the other declarations take no arguments

struct OwnerArray_1407D2EB0
{
    Owner_1407D2EB0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
};

// 0x00000001407D2EB0
void sub_00000001407D2EB0(OwnerArray_1407D2EB0* pArray, unsigned long long nCount)
{
    if (nCount > pArray->nCapacity)
    {
        unsigned long long nNewCapacity = pArray->nCapacity + (pArray->nCapacity >> 1);
        if (nNewCapacity < nCount)
            nNewCapacity = nCount;
        pArray->nCapacity = nNewCapacity;
        Owner_1407D2EB0* pNew = (Owner_1407D2EB0*)sub_0000000140B3AC60()->Allocate(nNewCapacity * 8, 16);
        Owner_1407D2EB0* pTo = pNew;
        for (Owner_1407D2EB0* pFrom = pArray->pData, *pEnd = pArray->pData + pArray->nSize; pFrom != pEnd; ++pFrom, ++pTo)
        {
            Object_1407D2EB0* pObject = pFrom->pObject;
            pTo->pObject = pObject;
            pFrom->pObject = nullptr;
        }
        Owner_1407D2EB0* pEnd = pArray->pData + pArray->nSize;
        for (Owner_1407D2EB0* p = pArray->pData; p != pEnd; ++p)
        {
            if (p->pObject)
                sub_00000001407DBB70(p->pObject);
        }
        if (!pArray->bNotOwned)
        {
            Owner_1407D2EB0* pOld = pArray->pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pArray->pData = pNew;
        pArray->bNotOwned = 0;
    }
}
