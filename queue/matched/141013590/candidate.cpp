struct sub_0000000141013590_Listener;
struct sub_0000000141013590_VTable
{
    void* pSlots[7];
    void (*pfnNotify)(sub_0000000141013590_Listener* pThis, void* pNull, void* pItem, void* pOwner);
};
struct sub_0000000141013590_Listener { sub_0000000141013590_VTable* pVTable; };
struct sub_0000000141013590_Inner { char pad[0x58]; sub_0000000141013590_Listener* pListener; };
struct sub_0000000141013590_Data { char pad[0x10]; sub_0000000141013590_Inner* pInner; };
struct sub_0000000141013590_Item { char pad[0x98]; sub_0000000141013590_Data* pData; };

// 0x0000000141013590
void sub_0000000141013590(void* pOwner, sub_0000000141013590_Item* pItem)
{
    if (pItem)
    {
        sub_0000000141013590_Listener* pListener = pItem->pData->pInner->pListener;
        if (pListener)
            pListener->pVTable->pfnNotify(pListener, 0, pItem, pOwner);
    }
}
