struct sub_0000000140EDE2E0_Owner
{
    char pad[0x60];
    void* pContext;
    void (*pfnNotify)(void* pContext, sub_0000000140EDE2E0_Owner* pOwner);
};

// 0x0000000140EDE2E0
void sub_0000000140EDE2E0(sub_0000000140EDE2E0_Owner* pOwner)
{
    pOwner->pfnNotify(pOwner->pContext, pOwner);
}
