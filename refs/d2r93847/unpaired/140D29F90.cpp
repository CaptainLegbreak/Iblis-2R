struct sub_0000000140D29F90_Owner
{
    void* pUnknown;                                  // +0x00
    void* pTarget;                                   // +0x08
};

void sub_0000000140D26F90(void* pTarget, void* pArg1, void* pArg2, void* pArg3, int nValue);   // 0x0000000140D26F90

// 0x0000000140D29F90
void sub_0000000140D29F90(sub_0000000140D29F90_Owner* pOwner, void* pArg1, void* pArg2)
{
    sub_0000000140D26F90(pOwner->pTarget, pArg1, pArg2, nullptr, 0);
}
