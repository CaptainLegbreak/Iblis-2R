struct Context_140B374D0
{
    unsigned char aUnknown00[0x890];
    unsigned char aHeap[1];   // 0x890
};

struct Range_140B37530
{
    int nStart;                    // 0x00
    int nEnd;                      // 0x04
};

struct Buffer_140B374D0
{
    unsigned char aUnknown00[0x10];
    Context_140B374D0* pContext;   // 0x10
    unsigned char aUnknown18[0x68 - 0x18];
    int nWanted;                   // 0x68
    unsigned char aUnknown6C[0x7C - 0x6C];
    int nLimit;                    // 0x7C
    unsigned char aUnknown80[0x98 - 0x80];
    void* pInline;                 // 0x98
    unsigned char aUnknownA0[0xA8 - 0xA0];
    unsigned int nInlineSize;      // 0xA8
    unsigned char aUnknownAC[0xC8 - 0xAC];
    int nSize;                     // 0xC8
    unsigned char aUnknownCC[4];
    void* volatile pData;          // 0xD0
    unsigned char aUnknownD8[0xE4 - 0xD8];
    Range_140B37530 tLimit;        // 0xE4
    Range_140B37530 tWanted;       // 0xEC
};

void sub_0000000140B374D0(Buffer_140B374D0* pBuffer);   // 0x0000000140B374D0
void* sub_0000000140B32460(void* pHeap, unsigned int nSize);   // 0x0000000140B32460

// Releases the buffer, then sizes it for nWanted (0x68): uses the inline storage when it is big enough, else allocates.
// 0x0000000140B37530
void sub_0000000140B37530(Buffer_140B374D0* pBuffer)
{
    sub_0000000140B374D0(pBuffer);
    int nWanted = pBuffer->nWanted;
    Range_140B37530 tWanted = { 0, nWanted };
    pBuffer->tWanted = tWanted;
    Range_140B37530 tLimit = { 0, pBuffer->nLimit };
    pBuffer->tLimit = tLimit;
    pBuffer->nSize = nWanted;
    if (pBuffer->nInlineSize < (unsigned int)nWanted)
        pBuffer->pData = sub_0000000140B32460(pBuffer->pContext->aHeap, nWanted);
    else
        pBuffer->pData = pBuffer->pInline;
}
