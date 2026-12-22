extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern int g_0000000141D38140;   // 0x0000000141D38140

struct Stream_140F6AD80
{
    unsigned char* pData;           // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nStride;           // 0x0C
    char unk0x10[0x08];
};

struct Buffer_140F6AD80
{
    char unk0x00[0x10];
    unsigned int nCount;            // 0x10
    char unk0x14[0x14];
    Stream_140F6AD80* pStreams;     // 0x28
    unsigned int nStreams;          // 0x30
};

bool sub_0000000140F15940(Buffer_140F6AD80* pBuffer);   // 0x0000000140F15940

// Grows the buffer by nCount elements and copies them, stream by stream, from pSource starting at element nFirst.
// 0x0000000140F6AD80
bool sub_0000000140F6AD80(Buffer_140F6AD80* pThis, const Buffer_140F6AD80* pSource, unsigned int nFirst, unsigned int nCount)
{
    if (!nCount)
        return true;

    const unsigned int nOld = pThis->nCount;
    const unsigned int nNew = nOld + nCount;
    pThis->nCount = nNew;
    for (unsigned int i = 0; i < pThis->nStreams; ++i)
        pThis->pStreams[i].nCount = nNew;

    if (nOld == (unsigned int)g_0000000141D38140 || !sub_0000000140F15940(pThis))
        return false;

    const unsigned int nStreams = pThis->nStreams < pSource->nStreams ? pThis->nStreams : pSource->nStreams;
    for (unsigned int i = 0; i < nStreams; ++i)
    {
        const Stream_140F6AD80& tDest = pThis->pStreams[i];
        const Stream_140F6AD80& tSource = pSource->pStreams[i];
        if (tDest.nStride)
            memcpy(tDest.pData + tDest.nStride * nOld, tSource.pData + tSource.nStride * nFirst, tDest.nStride * nCount);
    }
    return true;
}
