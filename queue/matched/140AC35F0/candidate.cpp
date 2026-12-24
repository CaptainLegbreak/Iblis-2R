struct Object_140AC6E00
{
    virtual void Slot0(int nArg);
};

typedef void (*Callback_140AC6E00)(void* pContext, Object_140AC6E00* pObject, void* pArg1, void* pArg2, bool bFlag, void* pArg3, int nArg4);

struct Hooks_140AC6E00
{
    char _pad00[0x08];
    Callback_140AC6E00 pfnNotify;   // 0x08
    void* pContext;                 // 0x10
};

Hooks_140AC6E00* sub_0000000140AB60C0();   // 0x0000000140AB60C0

struct Item_140AC35F0
{
    char unk0x00[0x18];
    Object_140AC6E00* pData;                // 0x18
    char unk0x20[8];
};

struct Table_140AC35F0
{
    int* pSlots;                            // 0x00
    Item_140AC35F0* pItems;                 // 0x08
    char unk0x10[0x10];
    unsigned int nSlots;                    // 0x20
    unsigned int nItems;                    // 0x24
};

// 0x0000000140AC35F0
void sub_0000000140AC35F0(Table_140AC35F0* pTable)
{
    if (pTable->pSlots)
    {
        for (unsigned int i = 0; i < pTable->nSlots; i++)
            pTable->pSlots[i] = -1;
    }
    for (unsigned int i = 0; i < pTable->nItems; i++)
    {
        Object_140AC6E00* pData = pTable->pItems[i].pData;
        Hooks_140AC6E00* pAlloc = sub_0000000140AB60C0();
        if (pData)
            pAlloc->pfnNotify(pAlloc->pContext, pData, 0, 0, true, 0, 0);
    }
    pTable->nItems = 0;
}
