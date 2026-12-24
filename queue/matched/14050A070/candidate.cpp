struct Element_14050A070
{
    int aData[21];                          // 0x00..0x53
};

struct Pool_14050A070
{
    char aPad[0x38];
    Element_14050A070* pElements;           // 0x38
};

template <typename T>
inline void Swap_14050A070(T& a, T& b)
{
    T tTmp = a;
    a = b;
    b = tTmp;
}

// 0x000000014050A070
void sub_000000014050A070(Pool_14050A070* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Swap_14050A070(pPool->pElements[nIndexA], pPool->pElements[nIndexB]);
}
