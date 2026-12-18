struct sub_0000000140A62F60_Value
{
    void* pData;                                     // +0x00
    int nValue;                                      // +0x08
};

struct sub_0000000140A62F60_Self
{
    char _unk0x00[0xB0];
    void* pData;                                     // +0xB0
    int nValue;                                      // +0xB8
};

// 0x0000000140A62F60
bool sub_0000000140A62F60(sub_0000000140A62F60_Self* pSelf, sub_0000000140A62F60_Value* pResult)
{
    sub_0000000140A62F60_Value tValue;
    tValue.pData = pSelf->pData;
    tValue.nValue = pSelf->nValue;
    *pResult = tValue;
    return true;
}
