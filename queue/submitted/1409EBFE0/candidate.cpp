struct sub_00000001409EBFE0_Table
{
    char pad[0x10];
    void (*pfnInvoke)(void* pOwner, void* pArg);
};

struct sub_00000001409EBFE0_Context
{
    char pad[0x2D8];
    sub_00000001409EBFE0_Table* pTable;
};

struct sub_00000001409EBFE0_Owner
{
    sub_00000001409EBFE0_Context* pContext;
};

// 0x00000001409EBFE0
void sub_00000001409EBFE0(sub_00000001409EBFE0_Owner* pOwner, void* pArg)
{
    pOwner->pContext->pTable->pfnInvoke(pOwner, pArg);
}
