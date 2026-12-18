struct sub_0000000141510D20_Result
{
    void* pFirst;
    void* pSecond;
    void* pThird;
    void* pFourth;
};

void* sub_0000000141510350(void* pSelf, sub_0000000141510D20_Result* pResult, unsigned char* pKey, void* pValue);   // 0x0000000141510350

// 0x0000000141510D20
void* sub_0000000141510D20(char* pThis, unsigned char nKey, void* pValue)
{
    sub_0000000141510D20_Result tResult;
    return sub_0000000141510350(pThis + 0x80, &tResult, &nKey, pValue);
}
