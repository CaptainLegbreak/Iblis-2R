struct Value_1409A3E70
{
    void* pFirst;
    void* pSecond;
};

struct Provider_1409A3E70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Value_1409A3E70 Slot2();
};

struct Context_1409A3E70
{
    char _pad000[0x58];
    int nType;                      // 0x58
    char _pad05C[0x100 - 0x5C];
    Provider_1409A3E70* pProvider;  // 0x100
};

struct Owner_1409A3E70
{
    Value_1409A3E70 sub_00000001409A3E70(Context_1409A3E70* pContext);
};

// 0x00000001409A3E70
Value_1409A3E70 Owner_1409A3E70::sub_00000001409A3E70(Context_1409A3E70* pContext)
{
    if (pContext->nType != 0x148)
    {
        return Value_1409A3E70();
    }
    return pContext->pProvider->Slot2();
}
