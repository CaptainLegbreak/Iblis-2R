struct sub_0000000140AF6470_VTable { void* pSlots[21]; void (*pfnCall)(void* pThis); };
struct sub_0000000140AF6470_Child { sub_0000000140AF6470_VTable* pVTable; };
struct sub_0000000140AF6470_Owner
{
    char pad[0x150];
    sub_0000000140AF6470_Child* pChild;
};

// 0x0000000140AF6470
sub_0000000140AF6470_Owner* sub_0000000140AF6470(sub_0000000140AF6470_Owner* pOwner)
{
    pOwner->pChild->pVTable->pfnCall(pOwner->pChild);
    return pOwner;
}
