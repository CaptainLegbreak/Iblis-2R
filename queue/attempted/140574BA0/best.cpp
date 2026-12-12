// iblis: std:c++17
struct D2IntArrayStrc
{
    char unk0x00[0x38];
    int* pValues;                           // 0x38
};

template <typename T>
inline void Swap(T& a, T& b)
{
    T tTemp = a;
    a = b;
    b = tTemp;
}

// 0x0000000140574BA0
void sub_0000000140574BA0(D2IntArrayStrc* pArray, __int64 nFirst, __int64 nSecond)
{
    int* pValues = pArray->pValues;
    const int nTemp = pValues[nSecond];
    pValues[nSecond] = pValues[nFirst];
    pValues[nFirst] = nTemp;
}
