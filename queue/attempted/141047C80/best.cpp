// Reads a shader-constant style value as a 4-component vector: 1 component is broadcast, 2 components repeat as
// (x, y, x, y), 3 components get w = 0, otherwise all four are copied.
struct Vector4_141047C80
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
    float w;                                // 0x0C
};

struct Value_141047C80
{
    char unk0x00[0x14];
    int nComponents;                        // 0x14
    char unk0x18[0x10];
    float* pData;                           // 0x28
};

// 0x0000000141047C80
Vector4_141047C80 sub_0000000141047C80(Value_141047C80* pValue)
{
    Vector4_141047C80 tResult;
    if (pValue->nComponents == 1)
    {
        const float f = pValue->pData[0];
        tResult.x = f;
        tResult.y = f;
        tResult.z = f;
        tResult.w = f;
        return tResult;
    }
    if (pValue->nComponents == 2)
    {
        const float* pData = pValue->pData;
        const float x = pData[0];
        const float y = pData[1];
        tResult.x = x;
        tResult.y = y;
        tResult.z = x;
        tResult.w = y;
        return tResult;
    }
    const float* pData = pValue->pData;
    tResult.x = pData[0];
    tResult.y = pData[1];
    tResult.z = pData[2];
    if (pValue->nComponents == 3)
        tResult.w = 0.0f;
    else
        tResult.w = pData[3];
    return tResult;
}
