struct sub_0000000140E5A010_Owner
{
    char pad[0x60];
    void* pContext;
    void (*pfnNotify)(void* pContext, sub_0000000140E5A010_Owner* pOwner);
};

// 0x0000000140E5A010
void sub_0000000140E5A010(sub_0000000140E5A010_Owner* pOwner)
{
    pOwner->pfnNotify(pOwner->pContext, pOwner);
}
