struct sub_0000000140FCFD10_Key
{
    void* pUnk00;                           // 0x00
    int nUnk08;                             // 0x08
    int nKind;                              // 0x0C
};

struct sub_0000000140FCFD10_Value
{
    void* pUnk00;                           // 0x00
    void* pUnk08;                           // 0x08
};

// 0x0000000141073E70
void sub_0000000141073E70(const sub_0000000140FCFD10_Key* pKey, const sub_0000000140FCFD10_Value* pValue);

// 0x0000000140FCFD10
void sub_0000000140FCFD10(const sub_0000000140FCFD10_Key* pKey, const sub_0000000140FCFD10_Value* pValue)
{
    int nKind = pKey->nKind != 0 ? pKey->nKind : 0xC;
    sub_0000000140FCFD10_Key tKey;
    tKey.pUnk00 = pKey->pUnk00;
    tKey.nUnk08 = pKey->nUnk08;
    tKey.nKind = nKind;
    sub_0000000140FCFD10_Value tValue = *pValue;
    sub_0000000141073E70(&tKey, &tValue);
}
