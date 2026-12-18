struct sub_0000000141BD1580_Result
{
    void* pValue;
};

void sub_0000000141BD1360(void* pSelf, sub_0000000141BD1580_Result* pResult, void* pFirst, void* pSecond, bool bFlag);   // 0x0000000141BD1360

// 0x0000000141BD1580
void* sub_0000000141BD1580(void* pSelf, void* pFirst, void* pSecond, bool bFlag)
{
    sub_0000000141BD1580_Result tResult;
    sub_0000000141BD1360(pSelf, &tResult, pFirst, pSecond, bFlag);
    return pSelf;
}
