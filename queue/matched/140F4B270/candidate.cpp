struct sub_0000000140F45730_Desc
{
    void* pData;                                     // +0x00
    int nCount;                                      // +0x08
    int nStride;                                     // +0x0C
    int nType;                                       // +0x10
};

struct sub_0000000140F45730_Callback
{
    void (*pfnVisit)();                              // +0x00
    int nAdjust;                                     // +0x08
};

struct sub_0000000140F45730_Source
{
    void* pData;                                     // +0x00
    int nCount;                                      // +0x08
    int nStride;                                     // +0x0C
};

void sub_0000000140F45730(void* pTarget, int nFlags, sub_0000000140F45730_Desc* pDesc, sub_0000000140F45730_Callback callback);   // 0x0000000140F45730
void sub_0000000140F46750();   // 0x0000000140F46750

// Builds a descriptor of type 0x21 over the source span (its own stride, no default) and hands it to the shared
// visitor with this entry's callback.
// 0x0000000140F4B270
void sub_0000000140F4B270(sub_0000000140F45730_Source* pSource, void* pTarget)
{
    sub_0000000140F45730_Desc desc;
    desc.pData = pSource->pData;
    desc.nCount = pSource->nCount;
    desc.nStride = pSource->nStride;
    desc.nType = 0x21;
    sub_0000000140F45730_Callback callback = { sub_0000000140F46750, 0 };
    sub_0000000140F45730(pTarget, 0, &desc, callback);
}
