struct Range_140F50FD0
{
    void* pBegin;
    int nCount;
    int nCapacity;

    Range_140F50FD0() : pBegin(0), nCount(0), nCapacity(0) {}
};

struct Target_140F51090
{
    char aPad0[0x38];
    int nLayer;                             // 0x38
};

void sub_0000000140F50340(Target_140F51090* pTarget, int nLayer, int nX, int nY, void* pOwner, void* pFirst, void* pSecond, void* pThird, void* pExtra);   // 0x0000000140F50340

// 0x0000000140F50FD0
void sub_0000000140F50FD0(void* pOwner, Target_140F51090* pTarget, void* pFirst, int nX, void* pThird)
{
    Range_140F50FD0 tRange;
    sub_0000000140F50340(pTarget, pTarget->nLayer, nX, 0, pOwner, pFirst, &tRange, pThird, nullptr);
}
