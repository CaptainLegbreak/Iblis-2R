struct sub_0000000140A7C6E0_VTable { void* pSlots[21]; void (*pfnCall)(void* pThis); };
struct sub_0000000140A7C6E0_Child { sub_0000000140A7C6E0_VTable* pVTable; };
struct sub_0000000140A7C6E0_Owner
{
    char pad[0x150];
    sub_0000000140A7C6E0_Child* pChild;
};

// 0x0000000140A7C6E0
sub_0000000140A7C6E0_Owner* sub_0000000140A7C6E0(sub_0000000140A7C6E0_Owner* pOwner)
{
    pOwner->pChild->pVTable->pfnCall(pOwner->pChild);
    return pOwner;
}
