struct D2Interface14092C060Strc
{
    virtual void Virtual00();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern D2Interface14092C060Strc* g_0000000141F25B80;   // 0x0000000141F25B80

#include <new>

struct Element_1409B6AA0
{
    unsigned long long aValues[3];
};

// An array; the top bit of the capacity word says the array does not own its storage.
struct Array_1409B6AA0
{
    Element_1409B6AA0* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

inline void* Allocate_1409B6AA0(unsigned long long nSize)
{
    if (!nSize)
        return nullptr;
    return g_0000000141F25B80->Alloc(nSize, 8);
}

// Makes room for nRequired entries, growing by at least nGrow; false when the allocation fails.
// 0x00000001409B6AA0
bool sub_00000001409B6AA0(Array_1409B6AA0* pArray, unsigned long long nRequired, unsigned long long nGrow)
{
    if (nRequired <= pArray->nCapacity)
        return true;
    unsigned long long nCapacity = pArray->nCapacity + nGrow;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    Element_1409B6AA0* pData = (Element_1409B6AA0*)Allocate_1409B6AA0(nCapacity * sizeof(Element_1409B6AA0));
    if (!pData)
        return false;
    pArray->nCapacity = nCapacity;
    Element_1409B6AA0* pDest = pData;
    for (Element_1409B6AA0* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p, ++pDest)
        new (pDest) Element_1409B6AA0(*p);
    if (!pArray->bNotOwned)
        g_0000000141F25B80->Free(pArray->pData);
    pArray->pData = pData;
    pArray->bNotOwned = 0;
    return true;
}
