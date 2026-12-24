// Forwards a draw request to the batch with the target's layer.
struct Target_140F51090
{
    char aPad0[0x38];
    int nLayer;
};

void sub_0000000140F50340(Target_140F51090* pTarget, int nLayer, int nX, int nY, void* pOwner, void* pFirst, void* pSecond, void* pThird, void* pExtra);   // 0x0000000140F50340

// 0x0000000140F51090
void sub_0000000140F51090(void* pOwner, Target_140F51090* pTarget, void* pFirst, void* pSecond, int nX, int nY, void* pThird)
{
    sub_0000000140F50340(pTarget, pTarget->nLayer, nX, nY, pOwner, pFirst, pSecond, pThird, nullptr);
}
