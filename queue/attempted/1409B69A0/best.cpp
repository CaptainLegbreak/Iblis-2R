struct D2Interface14092C060Strc
{
    virtual void Virtual00();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern D2Interface14092C060Strc* g_0000000141F25B80;   // 0x0000000141F25B80

// An array of pointers; the top bit of the capacity word says the array does not own its storage.
struct Array_1409B69A0
{
    void** pData;                               // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

inline void Move_1409B69A0(void** pFirst, void** pLast, void** pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
}

// Grows the storage to at least nRequired entries (by nGrow when that is more); false when the allocation fails.
inline bool Grow_1409B69A0(Array_1409B69A0* pArray, unsigned long long nRequired, unsigned long long nGrow)
{
    unsigned long long nCapacity = pArray->nCapacity + nGrow;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    unsigned long long nSize = nCapacity * sizeof(void*);
    if (!nSize)
        return false;
    void** pData = (void**)g_0000000141F25B80->Alloc(nSize, 8);
    if (!pData)
        return false;
    pArray->nCapacity = nCapacity;
    Move_1409B69A0(pArray->pData, pArray->pData + pArray->nCount, pData);
    if (!pArray->bNotOwned)
    {
        void** pOld = pArray->pData;
        g_0000000141F25B80->Free(pOld);
    }
    pArray->pData = pData;
    pArray->bNotOwned = 0;
    return true;
}

// Makes room for nRequired entries, growing by at least nGrow; false when the allocation fails.
// 0x00000001409B69A0
bool sub_00000001409B69A0(Array_1409B69A0* pArray, unsigned long long nRequired, unsigned long long nGrow)
{
    if (nRequired <= pArray->nCapacity)
        return true;
    return Grow_1409B69A0(pArray, nRequired, nGrow);
}
