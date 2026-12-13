struct Owner_140FD53B0
{
    char pad00[0x38];                       // 0x00
    int nId;                                // 0x38
};

void sub_0000000140FD4610(Owner_140FD53B0* pOwner, int nId, int nFirst, int nSecond, void* pContext, void* pArg1, void* pArg2, void* pArg3, void* pArg4);   // 0x0000000140FD4610

// 0x0000000140FD53B0
void sub_0000000140FD53B0(void* pContext, Owner_140FD53B0* pOwner, void* pArg1, void* pArg2, int nFirst, int nSecond, void* pArg3, void* pArg4)
{
    sub_0000000140FD4610(pOwner, pOwner->nId, nFirst, nSecond, pContext, pArg1, pArg2, pArg3, pArg4);
}
