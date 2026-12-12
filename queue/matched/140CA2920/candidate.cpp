// CodecEncodeSprite (D2CMP Codec.cpp). Shape from Iblis-Codex's 1.14d body (0x0060BDB0, credit Codex). D2R copies the
// literal runs with memcpy and keeps the cel's pixel data inline after its header.
typedef unsigned char uint8_t;
typedef unsigned __int64 size_t;

struct D2SpritePixelsStrc
{
    char unk0x00[0x04];
    int nWidth;                             // 0x04
    int nHeight;                            // 0x08
    char unk0x0C[0x28 - 0x0C];
    uint8_t* pPixels;                       // 0x28
    int nPitch;                             // 0x30
    int bTopDown;                           // 0x34
};

struct D2CelStrc
{
    char unk0x00[0x1C];
    unsigned int nLength;                   // 0x1C
    uint8_t pData[1];                       // 0x20
};

extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, size_t nSize);
void sub_00000001407D0360(const char* szMessage);   // 0x00000001407D0360

// 0x0000000140CA2920
int CodecEncodeSprite(D2SpritePixelsStrc* pSprite, D2CelStrc* pCel, uint8_t* pOutput)
{
    uint8_t* pDest = pOutput;
    uint8_t* pRow = pSprite->pPixels;
    const int nStep = pSprite->bTopDown ? pSprite->nPitch : -pSprite->nPitch;
    if (!pSprite->bTopDown)
        pRow += (pSprite->nHeight - 1) * pSprite->nPitch;

    for (int y = 0; y < pSprite->nHeight; )
    {
        int x = 0;
        while (x < pSprite->nWidth)
        {
            int nStart = x;
            while (x < pSprite->nWidth && !pRow[x])
                ++x;
            if (x >= pSprite->nWidth)
                break;
            if (x > nStart)
            {
                do
                {
                    int nCount = x - nStart;
                    if (nCount > 127)
                        nCount = 127;
                    *pDest++ = (uint8_t)(nCount | 0x80);
                    nStart += nCount;
                }
                while (nStart < x);
            }
            nStart = x;
            while (x < pSprite->nWidth && pRow[x])
                ++x;
            if (x > nStart)
            {
                do
                {
                    int nCount = x - nStart;
                    if (nCount > 127)
                        nCount = 127;
                    *pDest++ = (uint8_t)nCount;
                    memcpy(pDest, pRow + nStart, nCount);
                    pDest += nCount;
                    nStart += nCount;
                }
                while (nStart < x);
            }
        }
        *pDest++ = 0x80;
        ++y;
        pRow += nStep;
    }

    if (pDest != pCel->pData + pCel->nLength)
    {
        sub_00000001407D0360("Sprite Decompression Error");
        return 0;
    }
    return 1;
}
