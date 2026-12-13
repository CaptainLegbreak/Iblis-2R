struct D2WeightsStrc
{
    char pad0x00[0x40];
    float* pWeights;                        // 0x40
    unsigned int nCount;                    // 0x48
};

// The weight at the index, 1.0 past the end.
// 0x0000000140F841E0
float sub_0000000140F841E0(D2WeightsStrc* pWeights, unsigned char nIndex)
{
    unsigned int nSlot = nIndex;
    if (nSlot < pWeights->nCount)
        return pWeights->pWeights[nSlot];
    return 1.0f;
}
