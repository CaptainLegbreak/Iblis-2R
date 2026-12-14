class Item_1413BBD90
{
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void Clear();
};

struct Owner_1413BBD90
{
    void* pVTable;                          // 0x00
    char* pText;                            // 0x08
    unsigned long long nTextSize;           // 0x10
    char unk0x18[0x18];
    unsigned int n30;                                // 0x30
    Item_1413BBD90** ppItems;               // 0x38
    int nItems;                             // 0x40
    char unk0x44[0x0C];
    void* p50;                              // 0x50
};

inline void ClearText_1413BBD90(Owner_1413BBD90* pOwner)
{
    pOwner->pText[0] = '\0';
    pOwner->nTextSize = 0;
}

// Clears every item, then empties the list, the counter and the text.
// 0x00000001413BBD90
void sub_00000001413BBD90(Owner_1413BBD90* pOwner)
{
    pOwner->p50 = nullptr;
    for (int i = 0; i < pOwner->nItems; ++i)
    {
        Item_1413BBD90* pItem = pOwner->ppItems[i];
        pItem->Clear();
    }
    pOwner->nItems = 0;
    pOwner->n30 = 0;
    ClearText_1413BBD90(pOwner);
}
