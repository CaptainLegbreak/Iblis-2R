struct sub_0000000140F4BA90_Key
{
    void* pUnk00;                           // 0x00
    int nUnk08;                             // 0x08
    int nKind;                              // 0x0C
};

struct sub_0000000140F4BA90_Value
{
    void* pUnk00;                           // 0x00
    void* pUnk08;                           // 0x08
};

// 0x0000000140FD27F0
void sub_0000000140FD27F0(const sub_0000000140F4BA90_Key* pKey, const sub_0000000140F4BA90_Value* pValue);

// 0x0000000140F4BA90
void sub_0000000140F4BA90(const sub_0000000140F4BA90_Key* pKey, const sub_0000000140F4BA90_Value* pValue)
{
    int nKind = pKey->nKind != 0 ? pKey->nKind : 0xC;
    sub_0000000140F4BA90_Key tKey;
    tKey.pUnk00 = pKey->pUnk00;
    tKey.nUnk08 = pKey->nUnk08;
    tKey.nKind = nKind;
    sub_0000000140F4BA90_Value tValue = *pValue;
    sub_0000000140FD27F0(&tKey, &tValue);
}
