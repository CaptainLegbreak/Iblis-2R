#include <new>

extern int g_0000000141D38140;   // 0x0000000141D38140

struct View_1409CB3A0
{
    unsigned long long pData;               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

struct Entry_1409CB3A0
{
    unsigned int nId;                       // 0x00
    View_1409CB3A0 tView;                   // 0x08
    Entry_1409CB3A0() { nId = 0; }
};

struct EntryArray_1409CB3A0
{
    Entry_1409CB3A0* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    bool sub_00000001407EFEA0(unsigned int nCapacity);   // 0x00000001407EFEA0

    unsigned int Add()
    {
        unsigned int nIndex = nSize;
        unsigned int nNewSize = nIndex + 1;
        if (nIndex >= nCapacity)
        {
            unsigned int nGrow;
            if (!nNewSize)
                nGrow = nNewSize + 8;
            else
            {
                nGrow = nNewSize + 8 + (nNewSize >> 1);
                if (nGrow < nNewSize)
                    return g_0000000141D38140;
            }
            if (!sub_00000001407EFEA0(nGrow))
                return g_0000000141D38140;
        }
        Entry_1409CB3A0* pSlot = &pData[nIndex];
        nSize = nNewSize;
        if (pSlot)
            new (pSlot) Entry_1409CB3A0();
        return nIndex;
    }
};

struct Buffer_1409CB3A0
{
    unsigned int nCount;                    // 0x00
    char aPad04[4];
    unsigned long long pBase;               // 0x08
};

struct Desc_1409CB3A0
{
    char aPad00[8];
    unsigned int nStride;                   // 0x08
    char aPad0C[4];
    unsigned int nId;                       // 0x10
    unsigned int nCount;                    // 0x14
    unsigned int nOffset;                   // 0x18
    char aPad1C[4];
    Buffer_1409CB3A0* pBuffer;              // 0x20
};

struct Item_1409CB3A0
{
    void* pUnknown00;                       // 0x00
    Desc_1409CB3A0* pDesc;                  // 0x08
};

struct Object_1409CB3A0
{
    char aPad00[0x60];
    EntryArray_1409CB3A0 tEntries;          // 0x60
    char aPad70[0x10];
    Item_1409CB3A0* pItems;                 // 0x80
    unsigned long long nItems;              // 0x88
};

// Rebuilds the entry list with one view per item that has data.
// 0x00000001409CB3A0
bool sub_00000001409CB3A0(Object_1409CB3A0* pThis)
{
    EntryArray_1409CB3A0* pEntries = &pThis->tEntries;
    pEntries->nSize = 0;
    if ((unsigned int)pThis->nItems > pEntries->nCapacity && !pEntries->sub_00000001407EFEA0((unsigned int)pThis->nItems))
        return false;
    for (Item_1409CB3A0* pItem = pThis->pItems, *pEnd = pThis->pItems + pThis->nItems; pItem != pEnd; ++pItem)
    {
        if (!(pItem->pDesc->nCount > 0))
            continue;
        if (pEntries->Add() == g_0000000141D38140)
            return false;
        Entry_1409CB3A0* pEntry = &pEntries->pData[pEntries->nSize - 1];
        Desc_1409CB3A0* pDesc = pItem->pDesc;
        pEntry->nId = pDesc->nId;
        View_1409CB3A0 tView = {};
        if (pDesc->pBuffer->nCount > 0)
        {
            tView.nCount = pDesc->nCount;
            tView.nStride = pDesc->nStride;
            tView.pData = pDesc->nOffset + pDesc->pBuffer->pBase;
        }
        pEntry->tView = tView;
    }
    return true;
}
