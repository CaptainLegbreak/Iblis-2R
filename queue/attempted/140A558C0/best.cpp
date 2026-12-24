int sub_00000001413A64B0(void* pValue);   // 0x00000001413A64B0

struct sub_140A558C0_Pair
{
    void* pFirst;
    void* pSecond;
};

// 0x0000000140A558C0
int sub_0000000140A558C0(const sub_140A558C0_Pair* pPair)
{
    return sub_00000001413A64B0(pPair->pSecond) * 37 + sub_00000001413A64B0(pPair->pFirst);
}
