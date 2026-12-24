struct D2UnknownStrc
{
    char unk0x000[0x38];
    unsigned char* pBytes;                  // 0x38
};

template <typename T>
static inline void Swap(T& rLeft, T& rRight)
{
    T tTemp = rLeft;
    rLeft = rRight;
    rRight = tTemp;
}

// 0x00000001405076C0
void sub_00000001405076C0(D2UnknownStrc* pThis, long long nFirst, long long nSecond)
{
    Swap(pThis->pBytes[nSecond], pThis->pBytes[nFirst]);
}
