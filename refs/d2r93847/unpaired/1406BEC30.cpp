struct sub_00000001406BEC30_Pair
{
    void* pFirst;
    void* pSecond;
};

void* sub_00000001406F8A00(sub_00000001406BEC30_Pair* pPair, void* pObject);   // 0x00000001406F8A00

// 0x00000001406BEC30
void* sub_00000001406BEC30(void* pObject, void* pValue)
{
    sub_00000001406BEC30_Pair tPair;
    tPair.pFirst = nullptr;
    tPair.pSecond = pValue;
    return sub_00000001406F8A00(&tPair, pObject);
}
