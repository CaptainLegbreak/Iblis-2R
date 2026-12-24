struct sub_0000000140981A10_Table
{
    char pad[0x18];
    void (*pfnInvoke)(void* pOwner, void* pArg);
};

struct sub_0000000140981A10_Context
{
    char pad[0x298];
    sub_0000000140981A10_Table* pTable;
};

struct sub_0000000140981A10_Owner
{
    sub_0000000140981A10_Context* pContext;
};

// 0x0000000140981A10
void sub_0000000140981A10(sub_0000000140981A10_Owner* pOwner, void* pArg)
{
    pOwner->pContext->pTable->pfnInvoke(pOwner, pArg);
}
