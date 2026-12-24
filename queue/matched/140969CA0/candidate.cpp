struct sub_0000000140969CA0_Table
{
    void* p00;
    void* p08;
    void (*pRelease)(sub_0000000140969CA0_Table* pTable, void* pItem);
};
struct sub_0000000140969CA0_Pool
{
    char _00[0x20];
    void* pActive;
    void* p28;
    sub_0000000140969CA0_Table* pTable;
};
struct sub_0000000140969CA0_State
{
    char _000[0x4F0];
    sub_0000000140969CA0_Pool* pPool;
    char _4F8[0x20];
    void* pOverride;
};
struct sub_0000000140969CA0_Owner
{
    char _000[0x3A8];
    sub_0000000140969CA0_State* pState;
};

// 0x0000000140969CA0
void sub_0000000140969CA0(sub_0000000140969CA0_Owner* pOwner, void** ppItem)
{
    sub_0000000140969CA0_State* pState = pOwner->pState;
    if (pState->pOverride)
        return;
    sub_0000000140969CA0_Pool* pPool = pState->pPool;
    if (pPool && pPool->pActive)
    {
        void* pItem = *ppItem;
        sub_0000000140969CA0_Table* pTable = pPool->pTable;
        if (pItem)
            pTable->pRelease(pTable, pItem);
    }
    *ppItem = nullptr;
}
