// Reads a little-endian 16-bit value from an image decoder's input, refilling its buffer from the read callback when
// it runs dry (the stb_image layout).
struct ImageCallbacks_140BEF550
{
    int (*pfnRead)(void* pUser, char* pData, int nSize);   // 0x00
    void (*pfnSkip)(void* pUser, int nCount);              // 0x08
    int (*pfnEof)(void* pUser);                            // 0x10
};
struct ImageContext_140BEF550
{
    unsigned int nWidth;                        // 0x00
    unsigned int nHeight;                       // 0x04
    int nChannels;                              // 0x08
    int nOutChannels;                           // 0x0C
    ImageCallbacks_140BEF550 tIo;               // 0x10
    void* pIoUser;                              // 0x28
    int bReadFromCallbacks;                     // 0x30
    int nBufferLength;                          // 0x34
    unsigned char aBufferStart[128];            // 0x38
    unsigned char* pBuffer;                     // 0xB8
    unsigned char* pBufferEnd;                  // 0xC0
    unsigned char* pBufferOriginal;             // 0xC8
    unsigned char* pBufferOriginalEnd;          // 0xD0
};

static __forceinline void RefillBuffer_140BEF550(ImageContext_140BEF550* s)
{
    int (*pfnRead)(void* pUser, char* pData, int nSize) = s->tIo.pfnRead;
    int n = pfnRead(s->pIoUser, (char*)s->aBufferStart, s->nBufferLength);
    if (n == 0)
    {
        s->bReadFromCallbacks = 0;
        s->pBuffer = s->aBufferStart;
        s->pBufferEnd = s->aBufferStart + 1;
        *s->pBuffer = 0;
    }
    else
    {
        s->pBuffer = s->aBufferStart;
        s->pBufferEnd = s->aBufferStart + n;
    }
}

static __forceinline unsigned char Get8_140BEF550(ImageContext_140BEF550* s)
{
    if (s->pBuffer < s->pBufferEnd)
        return *s->pBuffer++;
    if (s->bReadFromCallbacks)
    {
        RefillBuffer_140BEF550(s);
        return *s->pBuffer++;
    }
    return 0;
}

struct stbi__context;

// 0x0000000140BEF550
int stbi__get16le(stbi__context* sArg)
{
    ImageContext_140BEF550* s = (ImageContext_140BEF550*)sArg;
    int z = Get8_140BEF550(s);
    return z + (Get8_140BEF550(s) << 8);
}
