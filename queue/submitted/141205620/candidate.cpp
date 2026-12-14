// 0x0000000141205620: writes optional field 1 (the default instance's value when unset) and field 2, then the unknown fields.

struct sub_000000014122C650Node
{
    void* p0;
    void* p8;
};

struct sub_000000014122C650Res
{
    void* p0;
    void* p8;
};

struct sub_000000014122C650Inner
{
    sub_000000014122C650Node* pNode;
    sub_000000014122C650Res* Get(sub_000000014122C650Res* pOut);   // 0x0000000140A6CCA0
};

struct Value_141205620;

struct Message
{
    const void* pVtbl;                      // 0x00
    sub_000000014122C650Inner tInner;       // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; };   // 0x10
    char unk0x14[4];
    Value_141205620* pFirst;                // 0x18
    void* pSecond;                          // 0x20
};

extern Message* g_0000000141E0FE30;   // 0x0000000141E0FE30
// iblis: differs the default instance of this message, read for its field 1 value when the object has none
sub_000000014122C650Res* sub_000000014118E480(int nField, Value_141205620* pValue, sub_000000014122C650Res* pOut);   // 0x000000014118E480
sub_000000014122C650Res* sub_0000000140713C40(int nField, void* pValue, sub_000000014122C650Res* pOut);   // 0x0000000140713C40

// 0x0000000141205620
sub_000000014122C650Res* sub_0000000141205620(Message* pThis, sub_000000014122C650Res* pOut)
{
    if (pThis->nFirstByte & 1)
        pOut = sub_000000014118E480(1, pThis->pFirst ? pThis->pFirst : g_0000000141E0FE30->pFirst, pOut);
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
        pOut = sub_0000000140713C40(2, pThis->pSecond, pOut);
    if (pThis->tInner.pNode && pThis->tInner.pNode->p8)
        return pThis->tInner.Get(pOut);
    return pOut;
}
