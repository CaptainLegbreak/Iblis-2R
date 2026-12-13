struct sub_00000001409DC8B0_Table
{
    void* p00;
    void* p08;
    void (*pRelease)(sub_00000001409DC8B0_Table* pTable, void* pItem);
};
struct sub_00000001409DC8B0_Pool
{
    char _00[0x20];
    void* pActive;
    void* p28;
    sub_00000001409DC8B0_Table* pTable;
};
struct sub_00000001409DC8B0_State
{
    char _000[0x4F0];
    sub_00000001409DC8B0_Pool* pPool;
    char _4F8[0x20];
    void* pOverride;
};
struct sub_00000001409DC8B0_Owner
{
    char _000[0x3A8];
    sub_00000001409DC8B0_State* pState;
};

// 0x00000001409DC8B0
void sub_00000001409DC8B0(sub_00000001409DC8B0_Owner* pOwner, void** ppItem)
{
    sub_00000001409DC8B0_State* pState = pOwner->pState;
    if (pState->pOverride)
        return;
    sub_00000001409DC8B0_Pool* pPool = pState->pPool;
    if (pPool && pPool->pActive)
    {
        void* pItem = *ppItem;
        sub_00000001409DC8B0_Table* pTable = pPool->pTable;
        if (pItem)
            pTable->pRelease(pTable, pItem);
    }
    *ppItem = nullptr;
}
