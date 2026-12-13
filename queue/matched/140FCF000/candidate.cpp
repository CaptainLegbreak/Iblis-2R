struct Source_140FCF000
{
    void* pData;                            // 0x00
    int n8;                                 // 0x08
    int nCount;                             // 0x0C, 0 means 4
};

struct Desc_140FC9A00
{
    void* pData;                            // 0x00
    int n8;                                 // 0x08
    int nCount;                             // 0x0C
    int nKind;                              // 0x10
};

struct Callback_140FC9A00
{
    void (*pfn)();                          // 0x00
    int nFlags;                             // 0x08
};

void sub_0000000140FCA240();   // 0x0000000140FCA240
void sub_0000000140FC9A00(void* pTarget, int a2, Desc_140FC9A00* pDesc, Callback_140FC9A00 callback);   // 0x0000000140FC9A00

// Describes pSource (kind 0x1F, count defaults to 4) and hands it to 0x140FC9A00 with callback 0x140FCA240.
// 0x0000000140FCF000
void sub_0000000140FCF000(Source_140FCF000* pSource, void* pTarget)
{
    Callback_140FC9A00 callback;
    callback.nFlags = 0;
    Desc_140FC9A00 desc;
    desc.nKind = 0x1F;
    int nCount = pSource->nCount ? pSource->nCount : 4;
    desc.pData = pSource->pData;
    desc.n8 = pSource->n8;
    desc.nCount = nCount;
    callback.pfn = sub_0000000140FCA240;
    sub_0000000140FC9A00(pTarget, 0, &desc, callback);
}
