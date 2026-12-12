struct sub_140576550_Entry
{
    float aValues[8];
};

struct sub_140576550_Array
{
    char pad0[0x38];
    sub_140576550_Entry* pData;
};

template <typename T>
inline void sub_140576550_Swap(T& tLeft, T& tRight)
{
    T tTemp = tLeft;
    tLeft = tRight;
    tRight = tTemp;
}

// 0x0000000140576550
void sub_0000000140576550(sub_140576550_Array* pArray, unsigned long long nFirst, unsigned long long nSecond)
{
    sub_140576550_Swap(pArray->pData[nFirst], pArray->pData[nSecond]);
}
