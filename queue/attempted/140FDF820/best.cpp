extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

// One entry of the pixel format table, indexed by format + 1.
struct FormatInfo_140F6B630
{
    unsigned int nKind;                     // 0x00
    char pad04[0xC];
    unsigned int nRowDwords;                // 0x10
    unsigned int nRank;                     // 0x14
    char pad18[8];
};
extern const FormatInfo_140F6B630 g_000000014165B130[];   // 0x000000014165B130

// A strided span of 4-byte values.
struct Span_140FDF820
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};
struct Request_140FDF820
{
    Span_140FDF820 tSpan;                   // 0x00
    unsigned int nKind;                     // 0x10
};
struct Image_140FDF820
{
    virtual void Slot0();
    virtual unsigned int GetFormat();
};
bool sub_0000000140FDC470(Image_140FDF820* pImage, Request_140FDF820* pRequest, Span_140FDF820* pData);   // 0x0000000140FDC470

struct Reader_140FDF820
{
    char pad00[0x20];
    Image_140FDF820* pImage;                // 0x20

    bool Read(Request_140FDF820* pRequest, Span_140FDF820* pData);
};

// Reads through the image when the request's kind matches the image format's; otherwise a span request (kind
// 0x1F) gets the data copied into it value by value (one memcpy when both are packed). Always true.
// 0x0000000140FDF820
bool Reader_140FDF820::Read(Request_140FDF820* pRequest, Span_140FDF820* pData)
{
    if (pImage && pRequest->nKind == g_000000014165B130[pImage->GetFormat() + 0x1F].nKind)
        return sub_0000000140FDC470(pImage, pRequest, pData);

    Span_140FDF820 tOut = pRequest->nKind == 0x1F ? pRequest->tSpan : Span_140FDF820{};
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
