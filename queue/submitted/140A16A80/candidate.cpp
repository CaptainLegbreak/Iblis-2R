struct Value_140A16A80
{
    void* pFirst;
    void* pSecond;
};

struct Provider_140A16A80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Value_140A16A80 Slot2();
};

struct Context_140A16A80
{
    char _pad000[0x58];
    int nType;                      // 0x58
    char _pad05C[0x100 - 0x5C];
    Provider_140A16A80* pProvider;  // 0x100
};

struct Owner_140A16A80
{
    Value_140A16A80 sub_0000000140A16A80(Context_140A16A80* pContext);
};

// 0x0000000140A16A80
Value_140A16A80 Owner_140A16A80::sub_0000000140A16A80(Context_140A16A80* pContext)
{
    if (pContext->nType != 0x148)
    {
        return Value_140A16A80();
    }
    return pContext->pProvider->Slot2();
}
