struct Element_140530D30
{
    int aData[19];                          // 0x00..0x4B (0x4C bytes)
};

struct Pool_140530D30
{
    char aPad[0x38];
    Element_140530D30* pElements;           // 0x38
};

template <typename T>
inline void Swap_140530D30(T& a, T& b)
{
    T tTmp = a;
    a = b;
    b = tTmp;
}

// 0x0000000140530D30
void sub_0000000140530D30(Pool_140530D30* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Swap_140530D30(pPool->pElements[nIndexA], pPool->pElements[nIndexB]);
}
