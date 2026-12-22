struct Element_140578A80
{
    int aData[21];                          // 0x00..0x53
};

struct Pool_140578A80
{
    char aPad[0x38];
    Element_140578A80* pElements;           // 0x38
};

template <typename T>
inline void Swap_140578A80(T& a, T& b)
{
    T tTmp = a;
    a = b;
    b = tTmp;
}

// 0x0000000140578A80
void sub_0000000140578A80(Pool_140578A80* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Swap_140578A80(pPool->pElements[nIndexA], pPool->pElements[nIndexB]);
}
