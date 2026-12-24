extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

// One entry of the pixel format table, indexed by format + 1.
struct FormatInfo_140EE7300
{
    unsigned int nKind;                     // 0x00
    char pad04[0xC];
    unsigned int nRowDwords;                // 0x10
    unsigned int nRank;                     // 0x14
    char pad18[8];
};
extern const FormatInfo_140EE7300 g_0000000141579390[];   // 0x0000000141579390

// A strided span of 4-byte values.
struct Span_140F5B550
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};
struct Request_140F5B550
{
    Span_140F5B550 tSpan;                   // 0x00
    unsigned int nKind;                     // 0x10
};
struct Image_140F5B550
{
    virtual void Slot0();
    virtual unsigned int GetFormat();
};
bool sub_0000000140F581A0(Image_140F5B550* pImage, Request_140F5B550* pRequest, Span_140F5B550* pData);   // 0x0000000140F581A0

struct Reader_140F5B550
{
    char pad00[0x20];
    Image_140F5B550* pImage;                // 0x20

    bool Read(Request_140F5B550* pRequest, Span_140F5B550* pData);
};

// Reads through the image when the request's kind matches the image format's; otherwise a span request (kind
// 0x1F) gets the data copied into it value by value (one memcpy when both are packed). Always true.
// 0x0000000140F5B550
bool Reader_140F5B550::Read(Request_140F5B550* pRequest, Span_140F5B550* pData)
{
    if (pImage && pRequest->nKind == g_0000000141579390[pImage->GetFormat() + 0x1F].nKind)
        return sub_0000000140F581A0(pImage, pRequest, pData);

    Span_140F5B550 tOut = pRequest->nKind == 0x1F ? pRequest->tSpan : Span_140F5B550{};
    if (tOut.pData == pData->pData)
        return true;
    if (!pData->pData || !pData->nCount || !tOut.pData || !tOut.nCount)
        return true;
    if (pData->nStride == tOut.nStride && tOut.nStride == 4)
    {
        memcpy(tOut.pData, pData->pData, tOut.nCount * 4);
        return true;
    }
    for (unsigned int i = 0; i < tOut.nCount; ++i)
        *(unsigned int*)(tOut.pData + i * tOut.nStride) = *(unsigned int*)(pData->pData + i * pData->nStride);
    return true;
}
