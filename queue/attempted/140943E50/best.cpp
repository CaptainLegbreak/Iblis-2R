struct D2Interface14092C060Strc
{
    virtual void Virtual00();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern D2Interface14092C060Strc* g_0000000141E36910;   // 0x0000000141E36910

#include <new>

struct Element_140943E50
{
    unsigned long long aValues[3];
};

// An array; the top bit of the capacity word says the array does not own its storage.
struct Array_140943E50
{
    Element_140943E50* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

inline void* Allocate_140943E50(unsigned long long nSize)
{
    if (!nSize)
        return nullptr;
    return g_0000000141E36910->Alloc(nSize, 8);
}

// Makes room for nRequired entries, growing by at least nGrow; false when the allocation fails.
// 0x0000000140943E50
bool sub_0000000140943E50(Array_140943E50* pArray, unsigned long long nRequired, unsigned long long nGrow)
{
    if (nRequired <= pArray->nCapacity)
        return true;
    unsigned long long nCapacity = pArray->nCapacity + nGrow;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    Element_140943E50* pData = (Element_140943E50*)Allocate_140943E50(nCapacity * sizeof(Element_140943E50));
    if (!pData)
        return false;
    pArray->nCapacity = nCapacity;
    Element_140943E50* pDest = pData;
    for (Element_140943E50* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p, ++pDest)
        new (pDest) Element_140943E50(*p);
    if (!pArray->bNotOwned)
        g_0000000141E36910->Free(pArray->pData);
    pArray->pData = pData;
    pArray->bNotOwned = 0;
    return true;
}
