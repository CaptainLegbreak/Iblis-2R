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

void sub_0000000140F45730(void* pTarget, void* pContext, sub_0000000140F45730_Desc* pDesc, sub_0000000140F45730_Callback callback);   // 0x0000000140F45730
// iblis: differs these entries pass a caller's pointer-sized context where the other wrappers pass 0
void sub_0000000140F464A0();   // 0x0000000140F464A0

// Builds a descriptor of this entry's type over the source span (stride defaults to the type's element size) and hands it, with the caller's context, to the shared visitor
// with this entry's callback.
// 0x0000000140F4AA90
void sub_0000000140F4AA90(sub_0000000140F45730_Source* pSource, void* pTarget, void* pContext)
{
    int nStride = pSource->nStride ? pSource->nStride : 12;
    sub_0000000140F45730_Desc desc;
    desc.pData = pSource->pData;
    desc.nCount = pSource->nCount;
    desc.nStride = nStride;
    desc.nType = 0x21;
    sub_0000000140F45730_Callback callback = { sub_0000000140F464A0, 0 };
    sub_0000000140F45730(pTarget, pContext, &desc, callback);
}
