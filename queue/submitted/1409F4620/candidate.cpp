struct sub_00000001409F4620_Table
{
    char pad[0x18];
    void (*pfnInvoke)(void* pOwner, void* pArg);
};

struct sub_00000001409F4620_Context
{
    char pad[0x298];
    sub_00000001409F4620_Table* pTable;
};

struct sub_00000001409F4620_Owner
{
    sub_00000001409F4620_Context* pContext;
};

// 0x00000001409F4620
void sub_00000001409F4620(sub_00000001409F4620_Owner* pOwner, void* pArg)
{
    pOwner->pContext->pTable->pfnInvoke(pOwner, pArg);
}
