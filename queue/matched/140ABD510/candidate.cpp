struct Owner_140AB8630
{
    void sub_0000000140AB8630(char* pMemory);   // 0x0000000140AB8630
};

struct Context_140ABD510
{
    unsigned char aUnknown00[0x890];
    unsigned char aHeap[1];   // 0x890
};

struct Buffer_140ABD510
{
    unsigned char aUnknown00[0x10];
    Context_140ABD510* pContext;   // 0x10
    unsigned char aUnknown18[0x98 - 0x18];
    void* pInline;                 // 0x98
    unsigned char aUnknownA0[0xC8 - 0xA0];
    int nSize;                     // 0xC8
    unsigned char aUnknownCC[4];
    void* volatile pData;          // 0xD0, volatile keeps the two exits writing in their own order
};

// 0x0000000140ABD510
void sub_0000000140ABD510(Buffer_140ABD510* pBuffer)
{
    void* pData = pBuffer->pData;
    if (pData && pData != pBuffer->pInline)
    {
        ((Owner_140AB8630*)(pBuffer->pContext->aHeap))->sub_0000000140AB8630((char*)pData);
        pBuffer->pData = nullptr;
        pBuffer->nSize = 0;
    }
    else
    {
        pBuffer->nSize = 0;
        pBuffer->pData = nullptr;
    }
}
