// Clears the owner: destroys every object in its list (first clearing any map entry that still points to it),
// frees the map and the list, then destroys and frees the 0x68-byte items.
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140934F90(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Object_140934F90
{
    virtual void Destroy(int nFlags);
};

struct Item_140934F90
{
    virtual void Destroy(int nFlags);
    char pad08[0x60];
};

struct Entry_140934F90
{
    void* pKey;                             // 0x00
    Object_140934F90* pObject;              // 0x08
};

template <class T>
struct Array_140934F90
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    T* begin() { return pData; }
    T* end() { return pData + nCount; }
    void Free()
    {
        nCount = 0;
        if (pData)
        {
            Free_140934F90(pData);
            pData = nullptr;
        }
        nCapacity = 0;
    }
};

struct ItemArray_140934F90
{
    Item_140934F90* pData;                  // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    void SetCount(unsigned int nNewCount)
    {
        unsigned int nOldCount = nCount;
        struct W_pItems_1 { Item_140934F90* v; }; W_pItems_1 w_pItems; w_pItems.v = pData; Item_140934F90*& pItems = w_pItems.v;
        long long nDelta = (int)(nNewCount - nOldCount);
        if (nDelta < 0)
        {
            Item_140934F90* pItem = &pItems[nOldCount + (long long)nDelta];
            for (long long n = -(long long)nDelta; n; --n, ++pItem)
                pItem->Destroy(0);
        }
        nCount = nNewCount;
    }
    void Free()
    {
        SetCount(0);
        if (pData)
        {
            Free_140934F90(pData);
            pData = nullptr;
        }
        nCapacity = 0;
    }
};

struct Owner_140934F90
{
    char pad00[0x38];
    ItemArray_140934F90 tItems;             // 0x38
    char pad48[0x08];
    int n50;                                // 0x50
    char pad54[0x0C];
    Array_140934F90<Object_140934F90*> tObjects;   // 0x60
    Array_140934F90<Entry_140934F90> tEntries;     // 0x70
};

// 0x0000000140934F90
void sub_0000000140934F90(Owner_140934F90* pThis)
{
    for (Object_140934F90* pObject : pThis->tObjects)
    {
        for (Entry_140934F90& tEntry : pThis->tEntries)
        {
            if (tEntry.pObject == pObject)
                tEntry.pObject = nullptr;
        }
        if (pObject)
        {
            pObject->Destroy(0);
            Free_140934F90(pObject);
        }
    }
    pThis->tEntries.Free();
    pThis->tObjects.Free();
    pThis->tItems.Free();
    pThis->n50 = 0;
}
