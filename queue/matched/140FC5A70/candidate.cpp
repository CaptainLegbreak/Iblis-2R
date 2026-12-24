inline float Max140FC5A70(float a, float b)
{
    return a > b ? a : b;
}

// The largest of four floats.
// 0x0000000140FC5A70
float sub_0000000140FC5A70(const float* pValues)
{
    return Max140FC5A70(Max140FC5A70(Max140FC5A70(pValues[1], pValues[0]), pValues[2]), pValues[3]);
}
