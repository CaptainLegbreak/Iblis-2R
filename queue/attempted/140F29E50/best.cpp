// Fills a pixel buffer with a repeating four-pixel pattern (one of two, chosen by the flag): sixteen bytes at a time
// when the pixels are four bytes apart, otherwise one 32-bit value per pixel at the buffer's stride.
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Buffer_140F29E50
{
    uint8_t* pData;                         // 0x00
    uint32_t nCount;                        // 0x08
    uint32_t nStride;                       // 0x0C
};

struct Pattern_140F29E50
{
    uint32_t aValues[4];
};

static const Pattern_140F29E50 s_tOn = { { 0x00000000, 0x0000ffff, 0xffffffff, 0xffff0000 } };    // 0x00000001417AFD50
static const Pattern_140F29E50 s_tOff = { { 0xffff0000, 0xffffffff, 0x0000ffff, 0x00000000 } };   // 0x00000001417AFD60

struct Filler_140F29E50
{
    void Fill(Buffer_140F29E50* pBuffer, bool bOn);
};

// 0x0000000140F29E50
void Filler_140F29E50::Fill(Buffer_140F29E50* pBuffer, bool bOn)
{
    const uint32_t nStride = pBuffer->nStride;
    const Pattern_140F29E50 tPattern = bOn ? s_tOn : s_tOff;
    if (nStride == 4)
    {
        Pattern_140F29E50* pPixel = reinterpret_cast<Pattern_140F29E50*>(pBuffer->pData);
        Pattern_140F29E50* pEnd = reinterpret_cast<Pattern_140F29E50*>(pBuffer->pData + pBuffer->nCount * 4ull);
        for (; pPixel < pEnd; ++pPixel)
            *pPixel = tPattern;
        return;
    }
    uint8_t* pPixel = pBuffer->pData;
    uint8_t* pEnd = pPixel + nStride * pBuffer->nCount;
    while (pPixel < pEnd)
    {
        *reinterpret_cast<uint32_t*>(pPixel) = tPattern.aValues[0];
        pPixel += nStride;
        *reinterpret_cast<uint32_t*>(pPixel) = tPattern.aValues[1];
        pPixel += nStride;
        *reinterpret_cast<uint32_t*>(pPixel) = tPattern.aValues[2];
        pPixel += nStride;
        *reinterpret_cast<uint32_t*>(pPixel) = tPattern.aValues[3];
        pPixel += nStride;
    }
}
