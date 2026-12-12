struct sub_0000000140FE6030_Value
{
    const int* pData;                       // 0x00
    char pad0x08[0x04];
    int nKind;                              // 0x0C

    ~sub_0000000140FE6030_Value() {}
};

// 0x0000000140FECDD0
void sub_0000000140FECDD0(void* pTarget, void* pContext, int nValue, void* pOwner);

// 0x0000000140FED1F0
void sub_0000000140FED1F0(void* pTarget, void* pContext, sub_0000000140FE6030_Value tValue, void* pOwner);

// 0x0000000140FE6030
void sub_0000000140FE6030(void* pOwner, void* pTarget, void* pContext, sub_0000000140FE6030_Value tValue)
{
    if (tValue.nKind == 0)
    {
        sub_0000000140FECDD0(pTarget, pContext, *tValue.pData, pOwner);
    }
    else
    {
        sub_0000000140FED1F0(pTarget, pContext, tValue, pOwner);
    }
}
