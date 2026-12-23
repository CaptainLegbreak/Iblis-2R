struct Object_140B40DC0
{
    virtual void Slot0(int nArg);
};

typedef void (*Callback_140B40DC0)(void* pContext, Object_140B40DC0* pObject, void* pArg1, void* pArg2, bool bFlag, void* pArg3, int nArg4);

struct Adapter_140B2F0D0
{
    char _pad00[0x08];
    Callback_140B40DC0 pfnNotify;   // 0x08
    void* pContext;                 // 0x10
};

Adapter_140B2F0D0* sub_0000000140B2F0D0();   // 0x0000000140B2F0D0

struct Item_140B3D5B0
{
    char unk0x00[0x18];
    Object_140B40DC0* pData;                // 0x18
    char unk0x20[8];
};

struct Table_140B3D5B0
{
    int* pSlots;                            // 0x00
    Item_140B3D5B0* pItems;                 // 0x08
    char unk0x10[0x10];
    unsigned int nSlots;                    // 0x20
    unsigned int nItems;                    // 0x24
};

// 0x0000000140B3D5B0
void sub_0000000140B3D5B0(Table_140B3D5B0* pTable)
{
    if (pTable->pSlots)
    {
        for (unsigned int i = 0; i < pTable->nSlots; i++)
            pTable->pSlots[i] = -1;
    }
    for (unsigned int i = 0; i < pTable->nItems; i++)
    {
        Object_140B40DC0* pData = pTable->pItems[i].pData;
        Adapter_140B2F0D0* pAlloc = sub_0000000140B2F0D0();
        if (pData)
            pAlloc->pfnNotify(pAlloc->pContext, pData, 0, 0, true, 0, 0);
    }
    pTable->nItems = 0;
}
