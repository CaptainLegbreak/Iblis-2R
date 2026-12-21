// 0x0000000140FB0C60  fills nCount integer points from two point arrays picked by an index list: with blending off
// each point is a copy of the first array's point; with it on, each is the first point moved towards the second
// by that entry's weight (truncated to integers).

struct Int2_140FB0C60
{
    int x;
    int y;
};

struct IndexList_140FB0C60
{
    const unsigned int* pData;
};

struct WeightList_140FB0C60
{
    const float* pData;
};

// 0x0000000140FB0C60
void sub_0000000140FB0C60(const Int2_140FB0C60* pFrom, const Int2_140FB0C60* pTo, const IndexList_140FB0C60& tIndices, const WeightList_140FB0C60& tWeights, Int2_140FB0C60* pOut, unsigned int nCount, int bBlend)
{
    if (nCount == 0)
        return;
    unsigned long long nOffset = 0;
    if (!bBlend)
    {
        unsigned long long n = nCount;
        do
        {
            *pOut++ = pFrom[*(const unsigned int*)((const char*)tIndices.pData + nOffset)];
            nOffset += 4;
        } while (--n);
        return;
    }
    unsigned long long n = nCount;
    do
    {
        unsigned int nIndex = *(const unsigned int*)((const char*)tIndices.pData + nOffset);
        float fWeight = *(const float*)((const char*)tWeights.pData + nOffset);
        nOffset += 4;
        Int2_140FB0C60 tPoint;
        tPoint.x = (int)((float)(pTo[nIndex].x - pFrom[nIndex].x) * fWeight + (float)pFrom[nIndex].x);
        tPoint.y = (int)((float)(pTo[nIndex].y - pFrom[nIndex].y) * fWeight + (float)pFrom[nIndex].y);
        *pOut++ = tPoint;
    } while (--n);
}
