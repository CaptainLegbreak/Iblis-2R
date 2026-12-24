extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Stream_140EE6A50
{
    unsigned char* pData;           // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nStride;           // 0x0C
    char unk0x10[0x08];
};

struct Buffer_140EE6A50
{
    char unk0x00[0x10];
    unsigned int nCount;            // 0x10
    char unk0x14[0x14];
    Stream_140EE6A50* pStreams;     // 0x28
    unsigned int nStreams;          // 0x30
};

bool sub_0000000140E91610(Buffer_140EE6A50* pBuffer);   // 0x0000000140E91610

// Grows the buffer by nCount elements and copies them, stream by stream, from pSource starting at element nFirst.
// 0x0000000140EE6A50
bool sub_0000000140EE6A50(Buffer_140EE6A50* pThis, const Buffer_140EE6A50* pSource, unsigned int nFirst, unsigned int nCount)
{
    if (!nCount)
        return true;

    const unsigned int nOld = pThis->nCount;
    const unsigned int nNew = nOld + nCount;
    pThis->nCount = nNew;
    for (unsigned int i = 0; i < pThis->nStreams; ++i)
        pThis->pStreams[i].nCount = nNew;

    if (nOld == (unsigned int)g_0000000141C48F60 || !sub_0000000140E91610(pThis))
        return false;

    const unsigned int nStreams = pThis->nStreams < pSource->nStreams ? pThis->nStreams : pSource->nStreams;
    for (unsigned int i = 0; i < nStreams; ++i)
    {
        const Stream_140EE6A50& tDest = pThis->pStreams[i];
        const Stream_140EE6A50& tSource = pSource->pStreams[i];
        if (tDest.nStride)
            memcpy(tDest.pData + tDest.nStride * nOld, tSource.pData + tSource.nStride * nFirst, tDest.nStride * nCount);
    }
    return true;
}
