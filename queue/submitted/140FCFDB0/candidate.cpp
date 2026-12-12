struct sub_0000000140FCFDB0_Key
{
    void* pUnk00;                           // 0x00
    int nUnk08;                             // 0x08
    int nKind;                              // 0x0C
};

struct sub_0000000140FCFDB0_Value
{
    void* pUnk00;                           // 0x00
    void* pUnk08;                           // 0x08
};

// 0x000000014104FF30
void sub_000000014104FF30(const sub_0000000140FCFDB0_Key* pKey, const sub_0000000140FCFDB0_Value* pValue);

// 0x0000000140FCFDB0
void sub_0000000140FCFDB0(const sub_0000000140FCFDB0_Key* pKey, const sub_0000000140FCFDB0_Value* pValue)
{
    int nKind = pKey->nKind != 0 ? pKey->nKind : 0xC;
    sub_0000000140FCFDB0_Key tKey;
    tKey.pUnk00 = pKey->pUnk00;
    tKey.nUnk08 = pKey->nUnk08;
    tKey.nKind = nKind;
    sub_0000000140FCFDB0_Value tValue = *pValue;
    sub_000000014104FF30(&tKey, &tValue);
}
