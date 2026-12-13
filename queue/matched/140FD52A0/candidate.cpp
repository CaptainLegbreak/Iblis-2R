struct Range_140FD52A0
{
    void* pBegin;
    int nCount;
    int nCapacity;

    Range_140FD52A0() : pBegin(0), nCount(0), nCapacity(0) {}
};

struct Target_140FD5360
{
    char aPad0[0x38];
    int nLayer;                             // 0x38
};

void sub_0000000140FD4610(Target_140FD5360* pTarget, int nLayer, int nX, int nY, void* pOwner, void* pFirst, void* pSecond, void* pThird, void* pExtra);   // 0x0000000140FD4610

// 0x0000000140FD52A0
void sub_0000000140FD52A0(void* pOwner, Target_140FD5360* pTarget, void* pFirst, int nX, void* pThird)
{
    Range_140FD52A0 tRange;
    sub_0000000140FD4610(pTarget, pTarget->nLayer, nX, 0, pOwner, pFirst, &tRange, pThird, nullptr);
}
