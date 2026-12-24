struct sub_140507B40_Entry
{
    float aValues[8];
};

struct sub_140507B40_Array
{
    char pad0[0x38];
    sub_140507B40_Entry* pData;
};

template <typename T>
inline void sub_140507B40_Swap(T& tLeft, T& tRight)
{
    T tTemp = tLeft;
    tLeft = tRight;
    tRight = tTemp;
}

// 0x0000000140507B40
void sub_0000000140507B40(sub_140507B40_Array* pArray, unsigned long long nFirst, unsigned long long nSecond)
{
    sub_140507B40_Swap(pArray->pData[nFirst], pArray->pData[nSecond]);
}
