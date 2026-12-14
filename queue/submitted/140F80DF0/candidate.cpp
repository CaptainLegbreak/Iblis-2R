// 0x0000000140F80DF0  fills a local 64-byte buffer from the owner's source, then forwards the owner's parts to sub_0000000140F81450

struct Source_140F80DF0
{
    char aUnk00[0x10];
    void* pData;                                     // +0x10
};

struct Owner_140F80DF0
{
    char aUnk00[0x60];
    Source_140F80DF0* pSource;                       // +0x60
    void* pFirst;                                    // +0x68
    void* pSecond;                                   // +0x70
    char aThird[0x08];                               // +0x78
    char aFourth[0x08];                              // +0x80
};

void sub_0000000140F618C0(char* pBuffer, void* pData);   // 0x0000000140F618C0
void sub_0000000140F81450(void* pOut, void* pFirst, Source_140F80DF0* pSource, void* pSecond, void* pThird, void* pFourth);   // 0x0000000140F81450

// 0x0000000140F80DF0
void sub_0000000140F80DF0(Owner_140F80DF0* pOwner, void* pOut)
{
    char aBuffer[0x40];
    sub_0000000140F618C0(aBuffer, pOwner->pSource->pData);
    sub_0000000140F81450(pOut, pOwner->pFirst, pOwner->pSource, pOwner->pSecond, pOwner->aThird, pOwner->aFourth);
}
