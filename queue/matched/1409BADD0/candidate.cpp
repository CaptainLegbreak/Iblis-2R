// Copies one vertex stream of a buffer into this object's 12-byte element array: maps the stream through
// sub_00000001409BB1A0 and copies nCount strided elements starting at element nFirst.
typedef unsigned int uint32_t;

struct Vector3_1409BADD0
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};

struct StreamView_1409BADD0
{
    char* pData;                            // 0x00
    uint32_t unk0x08;                       // 0x08
    uint32_t nStride;                       // 0x0C
};

struct Stream_1409BADD0
{
    char unk0x00[0x10];
    uint32_t nCount;                        // 0x10
};

struct Format_1409BADD0
{
    char unk0x00[0x10];
    uint32_t nFormat;                       // 0x10
};

struct Source_1409BADD0
{
    Format_1409BADD0* pFormat;              // 0x00
    char unk0x08[0x10];
    Stream_1409BADD0* pStream;              // 0x18
    uint32_t nFirst;                        // 0x20
};

struct Target_1409BADD0
{
    Vector3_1409BADD0* pElements;           // 0x00
};

void sub_00000001409BB1A0(Stream_1409BADD0* pStream, StreamView_1409BADD0* pView, uint32_t nFormat);   // 0x00000001409BB1A0

// 0x00000001409BADD0
void sub_00000001409BADD0(Target_1409BADD0* pThis, Source_1409BADD0* pSource)
{
    Stream_1409BADD0* pStream = pSource->pStream;
    const uint32_t nCount = pStream->nCount;
    Vector3_1409BADD0* pDst = &pThis->pElements[pSource->nFirst];
    StreamView_1409BADD0 tView;
    sub_00000001409BB1A0(pStream, &tView, pSource->pFormat->nFormat);
    uint32_t i = 0;
    if (nCount)
    {
        const uint32_t nStride = tView.nStride;
        char* pData = tView.pData;
        do
        {
            Vector3_1409BADD0 tValue = *(Vector3_1409BADD0*)(pData + nStride * i);
            ++i;
            *pDst++ = tValue;
        } while (i < nCount);
    }
}
