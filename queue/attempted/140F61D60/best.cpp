struct sub_0000000140F61D60_Value
{
    const int* pData;                       // 0x00
    char pad0x08[0x04];
    int nKind;                              // 0x0C

    ~sub_0000000140F61D60_Value() {}
};

// 0x0000000140F68B00
void sub_0000000140F68B00(void* pTarget, void* pContext, int nValue, void* pOwner);

// 0x0000000140F68F20
void sub_0000000140F68F20(void* pTarget, void* pContext, sub_0000000140F61D60_Value tValue, void* pOwner);

// 0x0000000140F61D60
void sub_0000000140F61D60(void* pOwner, void* pTarget, void* pContext, sub_0000000140F61D60_Value tValue)
{
    if (tValue.nKind == 0)
    {
        sub_0000000140F68B00(pTarget, pContext, *tValue.pData, pOwner);
    }
    else
    {
        sub_0000000140F68F20(pTarget, pContext, tValue, pOwner);
    }
}
