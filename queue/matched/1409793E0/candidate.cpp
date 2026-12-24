struct sub_00000001409793E0_Table
{
    char pad[0x18];
    void (*pfnInvoke)(void* pOwner, void* pArg);
};

struct sub_00000001409793E0_Context
{
    char pad[0x2D8];
    sub_00000001409793E0_Table* pTable;
};

struct sub_00000001409793E0_Owner
{
    sub_00000001409793E0_Context* pContext;
};

// 0x00000001409793E0
void sub_00000001409793E0(sub_00000001409793E0_Owner* pOwner, void* pArg)
{
    pOwner->pContext->pTable->pfnInvoke(pOwner, pArg);
}
