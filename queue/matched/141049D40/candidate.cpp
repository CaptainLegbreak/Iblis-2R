inline float Max141049D40(float a, float b)
{
    return a > b ? a : b;
}

// The largest of four floats.
// 0x0000000141049D40
float sub_0000000141049D40(const float* pValues)
{
    return Max141049D40(Max141049D40(Max141049D40(pValues[1], pValues[0]), pValues[2]), pValues[3]);
}
