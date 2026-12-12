int sub_00000001414352E0(void* pValue);   // 0x00000001414352E0

struct sub_140ACF650_Pair
{
    void* pFirst;
    void* pSecond;
};

// 0x0000000140ACF650
int sub_0000000140ACF650(const sub_140ACF650_Pair* pPair)
{
    return sub_00000001414352E0(pPair->pSecond) * 37 + sub_00000001414352E0(pPair->pFirst);
}
