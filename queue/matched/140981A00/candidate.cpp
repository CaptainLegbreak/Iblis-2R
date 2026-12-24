struct sub_0000000140981A00_Table
{
    char pad[0x10];
    void (*pfnInvoke)(void* pOwner, void* pArg);
};

struct sub_0000000140981A00_Context
{
    char pad[0x298];
    sub_0000000140981A00_Table* pTable;
};

struct sub_0000000140981A00_Owner
{
    sub_0000000140981A00_Context* pContext;
};

// 0x0000000140981A00
void sub_0000000140981A00(sub_0000000140981A00_Owner* pOwner, void* pArg)
{
    pOwner->pContext->pTable->pfnInvoke(pOwner, pArg);
}
