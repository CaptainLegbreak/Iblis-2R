// Converts a stream of 8-byte elements into floats for one channel: with the converter's format 0x1C, mode 1 uses
// the converter's fast routine for that channel when both streams are packed and 16-byte aligned, else element by
// element (0x141043180); other modes go to 0x1410410D0. Returns false when the converter is not ready.
struct Stream_140FCB060
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

typedef void (*Convert_140FCB060)(void* pContext, char* pIn, char* pOut, unsigned int nCount);

struct Converter_140FCB060
{
    char pad00[8];
    char tContext[8];                       // 0x08
    void* pReady;                           // 0x10
    char pad18[0x38];
    int nFormat;                            // 0x50
    char pad54[4];
    bool bFast;                             // 0x58
    char pad59[0x17];
    Convert_140FCB060 apfnConvert[4];       // 0x70
};

float sub_0000000141043180(Converter_140FCB060* pConverter, char* pElement, int nChannel);   // 0x0000000141043180
void sub_00000001410410D0(Converter_140FCB060* pConverter, Stream_140FCB060* pIn, Stream_140FCB060* pOut, int nChannel);   // 0x00000001410410D0

// 0x0000000140FCB060
bool sub_0000000140FCB060(Converter_140FCB060* pConverter, Stream_140FCB060* pIn, Stream_140FCB060* pOut, int nMode, int nChannel)
{
    if (!pConverter->pReady)
        return false;
    if (nMode != 1)
    {
        if (pConverter->nFormat == 0x1C)
        {
            sub_00000001410410D0(pConverter, pIn, pOut, nChannel);
            return true;
        }
        return false;
    }
    {
        if (pConverter->nFormat != 0x1C)
            return false;
        if (pIn->nStride == 8 && pOut->nStride == 4)
        {
            char* pInData = pIn->pData;
            char* pOutData = pOut->pData;
            if (!(((unsigned char)(unsigned long long)pOutData | (unsigned char)(unsigned long long)pInData) & 0xF) && pConverter->bFast)
            {
                Convert_140FCB060 pfnConvert = pConverter->apfnConvert[nChannel];
                if (pfnConvert)
                {
                    pfnConvert(pConverter->tContext, pInData, pOutData, pOut->nCount);
                    return true;
                }
            }
        }
        for (unsigned int i = 0; i < pOut->nCount; ++i)
            *(float*)(pOut->pData + i * pOut->nStride) = sub_0000000141043180(pConverter, pIn->pData + i * pIn->nStride, nChannel);
        return true;
    }
}
