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

struct Object_14057E3E0;

struct Owner_14057E3E0
{
    Object_14057E3E0* pObject;    // 0x00
};
void sub_000000014091C340(Object_14057E3E0* pObject);   // 0x000000014091C340
// iblis: differs calls the helper with the object pointer, so it takes a pointer while the other declarations take no arguments

struct OwnerArray_14057E3E0
{
    Owner_14057E3E0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x000000014057E3E0
void sub_000000014057E3E0(OwnerArray_14057E3E0* pArray, unsigned long long nCount)
{
    if (nCount > pArray->nCapacity)
    {
        unsigned long long nNewCapacity = pArray->nCapacity + (pArray->nCapacity >> 1);
        if (nNewCapacity < nCount)
            nNewCapacity = nCount;
        pArray->nCapacity = nNewCapacity;
        Owner_14057E3E0* pNew = (Owner_14057E3E0*)sub_0000000140BB4BD0()->Allocate(nNewCapacity * 8, 16);
        Owner_14057E3E0* pTo = pNew;
        for (Owner_14057E3E0* pFrom = pArray->pData, *pEnd = pArray->pData + pArray->nSize; pFrom != pEnd; ++pFrom, ++pTo)
        {
            Object_14057E3E0* pObject = pFrom->pObject;
            pTo->pObject = pObject;
            pFrom->pObject = nullptr;
        }
        Owner_14057E3E0* pEnd = pArray->pData + pArray->nSize;
        for (Owner_14057E3E0* p = pArray->pData; p != pEnd; ++p)
        {
            if (p->pObject)
                sub_000000014091C340(p->pObject);
        }
        if (!pArray->bNotOwned)
        {
            Owner_14057E3E0* pOld = pArray->pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pArray->pData = pNew;
        pArray->bNotOwned = 0;
    }
}
