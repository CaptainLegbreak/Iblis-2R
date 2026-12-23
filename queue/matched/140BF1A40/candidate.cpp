// An image stream: a buffer refilled from the reader callbacks, or a fixed block of memory.
struct ImageStream_140BF1A40
{
    char pad00[0x10];
    int (*pfnRead)(void* pUser, char* pData, int nSize);   // 0x10
    char pad18[0x10];
    void* pUser;                            // 0x28
    int bReadFromCallbacks;                 // 0x30
    int nBufferLength;                      // 0x34
    unsigned char aBuffer[0x80];            // 0x38
    unsigned char* pCursor;                 // 0xB8
    unsigned char* pEnd;                    // 0xC0
};

// Huffman bit reader state of a JPEG decoder.
struct JpegDecoder_140BF1A40
{
    ImageStream_140BF1A40* pStream;         // 0x00
    char pad08[0x4820 - 8];
    unsigned int nCodeBuffer;               // 0x4820
    int nCodeBits;                          // 0x4824
    unsigned char nMarker;                  // 0x4828
    char pad4829[3];
    int bNoMore;                            // 0x482C
};

static void RefillBuffer_140BF1A40(ImageStream_140BF1A40* pStream)
{
    int (*pfnRead)(void*, char*, int) = pStream->pfnRead;
    int nRead = pfnRead(pStream->pUser, (char*)pStream->aBuffer, pStream->nBufferLength);
    if (nRead == 0)
    {
        pStream->bReadFromCallbacks = 0;
        pStream->pCursor = pStream->aBuffer;
        pStream->pEnd = pStream->aBuffer + 1;
        *pStream->pCursor = 0;
    }
    else
    {
        pStream->pCursor = pStream->aBuffer;
        pStream->pEnd = pStream->aBuffer + nRead;
    }
}

static __forceinline unsigned char GetByte_140BF1A40(ImageStream_140BF1A40* pStream)
{
    if (pStream->pCursor < pStream->pEnd)
        return *pStream->pCursor++;
    if (pStream->bReadFromCallbacks)
    {
        RefillBuffer_140BF1A40(pStream);
        return *pStream->pCursor++;
    }
    return 0;
}

// Returns the pending marker, or reads the next marker after a run of 0xFF fill bytes (0xFF when none follows).
struct stbi__jpeg;

// 0x0000000140BF1A40
unsigned char stbi__get_marker(stbi__jpeg* j)
{
    JpegDecoder_140BF1A40* pDecoder = (JpegDecoder_140BF1A40*)j;
    unsigned char x;
    if (pDecoder->nMarker != 0xFF)
    {
        x = pDecoder->nMarker;
        pDecoder->nMarker = 0xFF;
        return x;
    }
    x = GetByte_140BF1A40(pDecoder->pStream);
    if (x != 0xFF)
        return 0xFF;
    while (x == 0xFF)
        x = GetByte_140BF1A40(pDecoder->pStream);
    return x;
}
