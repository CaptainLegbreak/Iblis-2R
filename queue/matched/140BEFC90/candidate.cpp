// An image stream: a buffer refilled from the reader callbacks, or a fixed block of memory.
struct ImageStream_140BEFC90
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
struct JpegDecoder_140BEFC90
{
    ImageStream_140BEFC90* pStream;         // 0x00
    char pad08[0x4820 - 8];
    unsigned int nCodeBuffer;               // 0x4820
    int nCodeBits;                          // 0x4824
    unsigned char nMarker;                  // 0x4828
    char pad4829[3];
    int bNoMore;                            // 0x482C
};

static void RefillBuffer_140BEFC90(ImageStream_140BEFC90* pStream)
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

static __forceinline unsigned char GetByte_140BEFC90(ImageStream_140BEFC90* pStream)
{
    if (pStream->pCursor < pStream->pEnd)
        return *pStream->pCursor++;
    if (pStream->bReadFromCallbacks)
    {
        RefillBuffer_140BEFC90(pStream);
        return *pStream->pCursor++;
    }
    return 0;
}

// Fills the bit buffer to more than 24 bits, stopping at a marker.
struct stbi__jpeg;

// 0x0000000140BEFC90
void stbi__grow_buffer_unsafe(stbi__jpeg* j)
{
    JpegDecoder_140BEFC90* pDecoder = (JpegDecoder_140BEFC90*)j;
    do
    {
        unsigned int nByte = pDecoder->bNoMore ? 0 : GetByte_140BEFC90(pDecoder->pStream);
        if (nByte == 0xFF)
        {
            int nNext = GetByte_140BEFC90(pDecoder->pStream);
            while (nNext == 0xFF)
                nNext = GetByte_140BEFC90(pDecoder->pStream);
            if (nNext != 0)
            {
                pDecoder->nMarker = (unsigned char)nNext;
                pDecoder->bNoMore = 1;
                return;
            }
        }
        pDecoder->nCodeBuffer |= nByte << (24 - pDecoder->nCodeBits);
        pDecoder->nCodeBits += 8;
    } while (pDecoder->nCodeBits <= 24);
}
