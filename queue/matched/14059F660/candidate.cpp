struct Element_14059F660
{
    int aData[19];                          // 0x00..0x4B (0x4C bytes)
};

struct Pool_14059F660
{
    char aPad[0x38];
    Element_14059F660* pElements;           // 0x38
};

template <typename T>
inline void Swap_14059F660(T& a, T& b)
{
    T tTmp = a;
    a = b;
    b = tTmp;
}

// 0x000000014059F660
void sub_000000014059F660(Pool_14059F660* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Swap_14059F660(pPool->pElements[nIndexA], pPool->pElements[nIndexB]);
}
