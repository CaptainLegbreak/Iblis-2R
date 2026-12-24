struct sub_0000000140F8F2C0_Listener;
struct sub_0000000140F8F2C0_VTable
{
    void* pSlots[7];
    void (*pfnNotify)(sub_0000000140F8F2C0_Listener* pThis, void* pNull, void* pItem, void* pOwner);
};
struct sub_0000000140F8F2C0_Listener { sub_0000000140F8F2C0_VTable* pVTable; };
struct sub_0000000140F8F2C0_Inner { char pad[0x58]; sub_0000000140F8F2C0_Listener* pListener; };
struct sub_0000000140F8F2C0_Data { char pad[0x10]; sub_0000000140F8F2C0_Inner* pInner; };
struct sub_0000000140F8F2C0_Item { char pad[0x98]; sub_0000000140F8F2C0_Data* pData; };

// 0x0000000140F8F2C0
void sub_0000000140F8F2C0(void* pOwner, sub_0000000140F8F2C0_Item* pItem)
{
    if (pItem)
    {
        sub_0000000140F8F2C0_Listener* pListener = pItem->pData->pInner->pListener;
        if (pListener)
            pListener->pVTable->pfnNotify(pListener, 0, pItem, pOwner);
    }
}
