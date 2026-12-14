// Over a strided array (count at 8, stride at 0xC): returns true when it is empty or its non-zero values at 0x10
// are not all the same; otherwise returns true only when every value is zero.
struct Element_14092A300
{
    char aUnk00[0x10];
    unsigned int nValue;                    // 0x10
};

struct View_14092A300
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

struct Range_14092A300
{
    char* pBegin;
    char* pEnd;
    unsigned long long nStride;
};

static inline bool AnyOther_14092A300(Range_14092A300 tRange, unsigned int nFirst)
{
    for (char* p = tRange.pBegin; p != tRange.pEnd; p += tRange.nStride)
    {
        unsigned int nValue = ((Element_14092A300*)p)->nValue;
        if (nValue != nFirst && nValue)
            return true;
    }
    return false;
}

// 0x000000014092A300
bool sub_000000014092A300(View_14092A300* pView)
{
    char* pBegin = pView->pData;
    if (!pBegin || !pView->nCount)
        return true;
    Range_14092A300 tRange;
    tRange.pBegin = pBegin;
    tRange.nStride = pView->nStride;
    tRange.pEnd = pBegin + pView->nStride * pView->nCount;
    unsigned int nFirst = 0;
    if (pBegin == tRange.pEnd)
        return true;
    for (char* p = pBegin; p != tRange.pEnd; p += tRange.nStride)
    {
        unsigned int nValue = ((Element_14092A300*)p)->nValue;
        if (nValue)
        {
            nFirst = nValue;
            break;
        }
    }
    if (AnyOther_14092A300(tRange, nFirst))
        return true;
    for (char* p = pBegin; p != tRange.pEnd; p += tRange.nStride)
    {
        if (((Element_14092A300*)p)->nValue > 0)
            return false;
    }
    return true;
}
