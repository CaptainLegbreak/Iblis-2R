// Forwards a draw request to the batch with the target's layer.
struct Target_140FD5360
{
    char aPad0[0x38];
    int nLayer;
};

void sub_0000000140FD4610(Target_140FD5360* pTarget, int nLayer, int nX, int nY, void* pOwner, void* pFirst, void* pSecond, void* pThird, void* pExtra);   // 0x0000000140FD4610

// 0x0000000140FD5360
void sub_0000000140FD5360(void* pOwner, Target_140FD5360* pTarget, void* pFirst, void* pSecond, int nX, int nY, void* pThird)
{
    sub_0000000140FD4610(pTarget, pTarget->nLayer, nX, nY, pOwner, pFirst, pSecond, pThird, nullptr);
}
