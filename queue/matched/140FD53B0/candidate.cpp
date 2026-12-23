struct Target_140FD5360
{
    char pad00[0x38];                       // 0x00
    int nId;                                // 0x38
};

void sub_0000000140FD4610(Target_140FD5360* pTarget, int nLayer, int nX, int nY, void* pOwner, void* pFirst, void* pSecond, void* pThird, void* pExtra);   // 0x0000000140FD4610

// 0x0000000140FD53B0
void sub_0000000140FD53B0(void* pContext, Target_140FD5360* pOwner, void* pArg1, void* pArg2, int nFirst, int nSecond, void* pArg3, void* pArg4)
{
    sub_0000000140FD4610(pOwner, pOwner->nId, nFirst, nSecond, pContext, pArg1, pArg2, pArg3, pArg4);
}
