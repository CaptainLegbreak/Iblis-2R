// 0x0000000140EFCAC0  fills a local 64-byte buffer from the owner's source, then forwards the owner's parts to sub_0000000140EFD120

struct Source_140EFCAC0
{
    char aUnk00[0x10];
    void* pData;                                     // +0x10
};

struct Owner_140EFCAC0
{
    char aUnk00[0x60];
    Source_140EFCAC0* pSource;                       // +0x60
    void* pFirst;                                    // +0x68
    void* pSecond;                                   // +0x70
    char aThird[0x08];                               // +0x78
    char aFourth[0x08];                              // +0x80
};

void sub_0000000140EDD590(char* pBuffer, void* pData);   // 0x0000000140EDD590
void sub_0000000140EFD120(void* pOut, void* pFirst, Source_140EFCAC0* pSource, void* pSecond, void* pThird, void* pFourth);   // 0x0000000140EFD120

// 0x0000000140EFCAC0
void sub_0000000140EFCAC0(Owner_140EFCAC0* pOwner, void* pOut)
{
    char aBuffer[0x40];
    sub_0000000140EDD590(aBuffer, pOwner->pSource->pData);
    sub_0000000140EFD120(pOut, pOwner->pFirst, pOwner->pSource, pOwner->pSecond, pOwner->aThird, pOwner->aFourth);
}
