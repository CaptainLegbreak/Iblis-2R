struct sub_00000001409F4610_Table
{
    char pad[0x10];
    void (*pfnInvoke)(void* pOwner, void* pArg);
};

struct sub_00000001409F4610_Context
{
    char pad[0x298];
    sub_00000001409F4610_Table* pTable;
};

struct sub_00000001409F4610_Owner
{
    sub_00000001409F4610_Context* pContext;
};

// 0x00000001409F4610
void sub_00000001409F4610(sub_00000001409F4610_Owner* pOwner, void* pArg)
{
    pOwner->pContext->pTable->pfnInvoke(pOwner, pArg);
}
