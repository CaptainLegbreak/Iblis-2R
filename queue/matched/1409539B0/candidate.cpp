struct D2Interface14092C060Strc
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern D2Interface14092C060Strc* g_0000000141F25B80;   // 0x0000000141F25B80

struct Entry_140953FE0
{
    char aData[0x20];
};

struct Array_140953A70
{
    Entry_140953FE0* pData;           // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10, top bit: the storage is not owned
};

void sub_0000000140953A70(Array_140953A70* pArray, Entry_140953FE0* pDest);   // 0x0000000140953A70

// Shrinks owned storage to the current size (frees it when empty).
// 0x00000001409539B0
void sub_00000001409539B0(Array_140953A70* pThis)
{
    if (pThis->nSize < (pThis->nCapacity & 0x7FFFFFFFFFFFFFFF) && (long long)pThis->nCapacity >= 0)
    {
        if (pThis->nSize != 0)
        {
            unsigned long long nBytes = pThis->nSize * sizeof(Entry_140953FE0);
            if (nBytes == 0)
                return;
            Entry_140953FE0* pNew = static_cast<Entry_140953FE0*>(g_0000000141F25B80->Allocate(nBytes, 8));
            if (pNew)
            {
                sub_0000000140953A70(pThis, pNew);
                pThis->pData = pNew;
                pThis->nCapacity = pThis->nSize & 0x7FFFFFFFFFFFFFFF;
            }
        }
        else
        {
            if ((long long)pThis->nCapacity >= 0)
                g_0000000141F25B80->Free(pThis->pData);
            pThis->pData = nullptr;
            pThis->nCapacity &= 0x8000000000000000;
        }
    }
}
