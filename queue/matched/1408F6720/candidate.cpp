struct Source_1408F6720
{
    void* pData;                            // 0x00
};
bool sub_00000001408F6500(Source_1408F6720* pSource, void* p2, const int* pChannel, int nChannels, float fTime, float* pOut);   // 0x00000001408F6500

// Reads a three-component value: as one channel when there is one, otherwise component by component.
// 0x00000001408F6720
bool sub_00000001408F6720(Source_1408F6720* pSource, void* p2, const int* pChannels, float fTime, float* pOut)
{
    if (!pSource->pData)
        return false;
    if (sub_00000001408F6500(pSource, p2, &pChannels[0], 3, fTime, pOut))
        return true;
    bool bFound = true;
    bFound &= sub_00000001408F6500(pSource, p2, &pChannels[1], 1, fTime, &pOut[0]);
    bFound &= sub_00000001408F6500(pSource, p2, &pChannels[2], 1, fTime, &pOut[1]);
    bFound &= sub_00000001408F6500(pSource, p2, &pChannels[3], 1, fTime, &pOut[2]);
    return bFound;
}
