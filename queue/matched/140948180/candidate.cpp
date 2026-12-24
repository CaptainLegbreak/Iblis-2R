// Copies one vertex stream of a buffer into this object's 12-byte element array: maps the stream through
// sub_0000000140948550 and copies nCount strided elements starting at element nFirst.
typedef unsigned int uint32_t;

struct Vector3_140948180
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};

struct StreamView_140948180
{
    char* pData;                            // 0x00
    uint32_t unk0x08;                       // 0x08
    uint32_t nStride;                       // 0x0C
};

struct Stream_140948180
{
    char unk0x00[0x10];
    uint32_t nCount;                        // 0x10
};

struct Format_140948180
{
    char unk0x00[0x10];
    uint32_t nFormat;                       // 0x10
};

struct Source_140948180
{
    Format_140948180* pFormat;              // 0x00
    char unk0x08[0x10];
    Stream_140948180* pStream;              // 0x18
    uint32_t nFirst;                        // 0x20
};

struct Target_140948180
{
    Vector3_140948180* pElements;           // 0x00
};

void sub_0000000140948550(Stream_140948180* pStream, StreamView_140948180* pView, uint32_t nFormat);   // 0x0000000140948550

// 0x0000000140948180
void sub_0000000140948180(Target_140948180* pThis, Source_140948180* pSource)
{
    Stream_140948180* pStream = pSource->pStream;
    const uint32_t nCount = pStream->nCount;
    Vector3_140948180* pDst = &pThis->pElements[pSource->nFirst];
    StreamView_140948180 tView;
    sub_0000000140948550(pStream, &tView, pSource->pFormat->nFormat);
    uint32_t i = 0;
    if (nCount)
    {
        const uint32_t nStride = tView.nStride;
        char* pData = tView.pData;
        do
        {
            Vector3_140948180 tValue = *(Vector3_140948180*)(pData + nStride * i);
            ++i;
            *pDst++ = tValue;
        } while (i < nCount);
    }
}
