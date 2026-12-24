// Clears the owner: destroys every object in its list (first clearing any map entry that still points to it),
// frees the map and the list, then destroys and frees the 0x68-byte items.
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_1408C3720(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Object_1408C3720
{
    virtual void Destroy(int nFlags);
};

struct Item_1408C3720
{
    virtual void Destroy(int nFlags);
    char pad08[0x60];
};

struct Entry_1408C3720
{
    void* pKey;                             // 0x00
    Object_1408C3720* pObject;              // 0x08
};

template <class T>
struct Array_1408C3720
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
            Free_1408C3720(pData);
            pData = nullptr;
        }
        nCapacity = 0;
    }
};

struct ItemArray_1408C3720
{
    Item_1408C3720* pData;                  // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    void SetCount(unsigned int nNewCount)
    {
        unsigned int nOldCount = nCount;
        struct W_pItems_1 { Item_1408C3720* v; }; W_pItems_1 w_pItems; w_pItems.v = pData; Item_1408C3720*& pItems = w_pItems.v;
        long long nDelta = (int)(nNewCount - nOldCount);
        if (nDelta < 0)
        {
            Item_1408C3720* pItem = &pItems[nOldCount + (long long)nDelta];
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
            Free_1408C3720(pData);
            pData = nullptr;
        }
        nCapacity = 0;
    }
};

struct Owner_1408C3720
{
    char pad00[0x38];
    ItemArray_1408C3720 tItems;             // 0x38
    char pad48[0x08];
    int n50;                                // 0x50
    char pad54[0x0C];
    Array_1408C3720<Object_1408C3720*> tObjects;   // 0x60
    Array_1408C3720<Entry_1408C3720> tEntries;     // 0x70
};

// 0x00000001408C3720
void sub_00000001408C3720(Owner_1408C3720* pThis)
{
    for (Object_1408C3720* pObject : pThis->tObjects)
    {
        for (Entry_1408C3720& tEntry : pThis->tEntries)
        {
            if (tEntry.pObject == pObject)
                tEntry.pObject = nullptr;
        }
        if (pObject)
        {
            pObject->Destroy(0);
            Free_1408C3720(pObject);
        }
    }
    pThis->tEntries.Free();
    pThis->tObjects.Free();
    pThis->tItems.Free();
    pThis->n50 = 0;
}
