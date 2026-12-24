#include <new>

extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct View_140958790
{
    unsigned long long pData;               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

struct Entry_140958790
{
    unsigned int nId;                       // 0x00
    View_140958790 tView;                   // 0x08
    Entry_140958790() { nId = 0; }
};

struct EntryArray_140958790
{
    Entry_140958790* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    bool sub_000000014077ED80(unsigned int nCapacity);   // 0x000000014077ED80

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
                    return g_0000000141C48F60;
            }
            if (!sub_000000014077ED80(nGrow))
                return g_0000000141C48F60;
        }
        Entry_140958790* pSlot = &pData[nIndex];
        nSize = nNewSize;
        if (pSlot)
            new (pSlot) Entry_140958790();
        return nIndex;
    }
};

struct Buffer_140958790
{
    unsigned int nCount;                    // 0x00
    char aPad04[4];
    unsigned long long pBase;               // 0x08
};

struct Desc_140958790
{
    char aPad00[8];
    unsigned int nStride;                   // 0x08
    char aPad0C[4];
    unsigned int nId;                       // 0x10
    unsigned int nCount;                    // 0x14
    unsigned int nOffset;                   // 0x18
    char aPad1C[4];
    Buffer_140958790* pBuffer;              // 0x20
};

struct Item_140958790
{
    void* pUnknown00;                       // 0x00
    Desc_140958790* pDesc;                  // 0x08
};

struct Object_140958790
{
    char aPad00[0x60];
    EntryArray_140958790 tEntries;          // 0x60
    char aPad70[0x10];
    Item_140958790* pItems;                 // 0x80
    unsigned long long nItems;              // 0x88
};

// Rebuilds the entry list with one view per item that has data.
// 0x0000000140958790
bool sub_0000000140958790(Object_140958790* pThis)
{
    EntryArray_140958790* pEntries = &pThis->tEntries;
    pEntries->nSize = 0;
    if ((unsigned int)pThis->nItems > pEntries->nCapacity && !pEntries->sub_000000014077ED80((unsigned int)pThis->nItems))
        return false;
    for (Item_140958790* pItem = pThis->pItems, *pEnd = pThis->pItems + pThis->nItems; pItem != pEnd; ++pItem)
    {
        if (!(pItem->pDesc->nCount > 0))
            continue;
        if (pEntries->Add() == g_0000000141C48F60)
            return false;
        Entry_140958790* pEntry = &pEntries->pData[pEntries->nSize - 1];
        Desc_140958790* pDesc = pItem->pDesc;
        pEntry->nId = pDesc->nId;
        View_140958790 tView = {};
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
