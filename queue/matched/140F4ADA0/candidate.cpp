struct Source_140F4ADA0
{
    void* pData;                            // 0x00
    int n8;                                 // 0x08
    int nCount;                             // 0x0C, 0 means 4
};

struct Desc_140F45730
{
    void* pData;                            // 0x00
    int n8;                                 // 0x08
    int nCount;                             // 0x0C
    int nKind;                              // 0x10
};

struct Callback_140F45730
{
    void (*pfn)();                          // 0x00
    int nFlags;                             // 0x08
};

void sub_0000000140F46070();   // 0x0000000140F46070
void sub_0000000140F45730(void* pTarget, int a2, Desc_140F45730* pDesc, Callback_140F45730 callback);   // 0x0000000140F45730

// Describes pSource (kind 0x1F, count defaults to 4) and hands it to 0x140F45730 with callback 0x140F46070.
// 0x0000000140F4ADA0
void sub_0000000140F4ADA0(Source_140F4ADA0* pSource, void* pTarget)
{
    Callback_140F45730 callback;
    callback.nFlags = 0;
    Desc_140F45730 desc;
    desc.nKind = 0x1F;
    int nCount = pSource->nCount ? pSource->nCount : 4;
    desc.pData = pSource->pData;
    desc.n8 = pSource->n8;
    desc.nCount = nCount;
    callback.pfn = sub_0000000140F46070;
    sub_0000000140F45730(pTarget, 0, &desc, callback);
}
