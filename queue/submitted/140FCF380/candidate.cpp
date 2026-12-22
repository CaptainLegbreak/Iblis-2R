struct sub_0000000140FC9A00_Desc
{
    void* pData;                                     // +0x00
    int nCount;                                      // +0x08
    int nStride;                                     // +0x0C
    int nType;                                       // +0x10
};

struct sub_0000000140FC9A00_Callback
{
    void (*pfnVisit)();                              // +0x00
    int nAdjust;                                     // +0x08
};

struct sub_0000000140FC9A00_Source
{
    void* pData;                                     // +0x00
    int nCount;                                      // +0x08
    int nStride;                                     // +0x0C
};

void sub_0000000140FC9A00(void* pTarget, void* pContext, sub_0000000140FC9A00_Desc* pDesc, sub_0000000140FC9A00_Callback callback);   // 0x0000000140FC9A00
// iblis: differs these entries pass a caller's pointer-sized context where the other wrappers pass 0
void sub_0000000140FCAA20();   // 0x0000000140FCAA20

// Copies the source span into a descriptor of this entry's type and hands it to the shared visitor with this
// entry's callback, passing the caller's context on.
// 0x0000000140FCF380
void sub_0000000140FCF380(sub_0000000140FC9A00_Source* pSource, void* pTarget, void* pContext)
{
    sub_0000000140FC9A00_Desc desc;
    desc.pData = pSource->pData;
    desc.nCount = pSource->nCount;
    desc.nStride = pSource->nStride;
    desc.nType = 0x21;
    sub_0000000140FC9A00_Callback callback = { sub_0000000140FCAA20, 0 };
    sub_0000000140FC9A00(pTarget, pContext, &desc, callback);
}
