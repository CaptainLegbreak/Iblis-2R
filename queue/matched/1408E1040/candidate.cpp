struct D2Interface14092C060Strc
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern D2Interface14092C060Strc* g_0000000141E36910;   // 0x0000000141E36910

struct Entry_1408E12D0
{
    char aData[0x20];
};

struct Array_1408E1100
{
    Entry_1408E12D0* pData;           // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10, top bit: the storage is not owned
};

void sub_00000001408E1100(Array_1408E1100* pArray, Entry_1408E12D0* pDest);   // 0x00000001408E1100

// Shrinks owned storage to the current size (frees it when empty).
// 0x00000001408E1040
void sub_00000001408E1040(Array_1408E1100* pThis)
{
    if (pThis->nSize < (pThis->nCapacity & 0x7FFFFFFFFFFFFFFF) && (long long)pThis->nCapacity >= 0)
    {
        if (pThis->nSize != 0)
        {
            unsigned long long nBytes = pThis->nSize * sizeof(Entry_1408E12D0);
            if (nBytes == 0)
                return;
            Entry_1408E12D0* pNew = static_cast<Entry_1408E12D0*>(g_0000000141E36910->Allocate(nBytes, 8));
            if (pNew)
            {
                sub_00000001408E1100(pThis, pNew);
                pThis->pData = pNew;
                pThis->nCapacity = pThis->nSize & 0x7FFFFFFFFFFFFFFF;
            }
        }
        else
        {
            if ((long long)pThis->nCapacity >= 0)
                g_0000000141E36910->Free(pThis->pData);
            pThis->pData = nullptr;
            pThis->nCapacity &= 0x8000000000000000;
        }
    }
}
