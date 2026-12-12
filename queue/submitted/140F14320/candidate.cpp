// 0x0000000140F14320
float sub_0000000140F14320(const float* pSize)
{
    float fResult = pSize[0];
    for (int i = 1; i < 3; ++i)
        fResult *= pSize[i];
    return fResult;
}
