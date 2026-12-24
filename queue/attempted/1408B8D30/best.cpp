// Over a strided array (count at 8, stride at 0xC): returns true when it is empty or its non-zero values at 0x10
// are not all the same; otherwise returns true only when every value is zero.
struct Element_1408B8D30
{
    char aUnk00[0x10];
    unsigned int nValue;                    // 0x10
};

struct View_1408B8D30
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

struct Range_1408B8D30
{
    char* pBegin;
    char* pEnd;
    unsigned long long nStride;
};

static inline bool AnyOther_1408B8D30(Range_1408B8D30 tRange, unsigned int nFirst)
{
    for (char* p = tRange.pBegin; p != tRange.pEnd; p += tRange.nStride)
    {
        unsigned int nValue = ((Element_1408B8D30*)p)->nValue;
        if (nValue != nFirst && nValue)
            return true;
    }
    return false;
}

// 0x00000001408B8D30
bool sub_00000001408B8D30(View_1408B8D30* pView)
{
    char* pBegin = pView->pData;
    if (!pBegin || !pView->nCount)
        return true;
    Range_1408B8D30 tRange;
    tRange.pBegin = pBegin;
    tRange.nStride = pView->nStride;
    tRange.pEnd = pBegin + pView->nStride * pView->nCount;
    unsigned int nFirst = 0;
    if (pBegin == tRange.pEnd)
        return true;
    for (char* p = pBegin; p != tRange.pEnd; p += tRange.nStride)
    {
        unsigned int nValue = ((Element_1408B8D30*)p)->nValue;
        if (nValue)
        {
            nFirst = nValue;
            break;
        }
    }
    if (AnyOther_1408B8D30(tRange, nFirst))
        return true;
    for (char* p = pBegin; p != tRange.pEnd; p += tRange.nStride)
    {
        if (((Element_1408B8D30*)p)->nValue > 0)
            return false;
    }
    return true;
}
