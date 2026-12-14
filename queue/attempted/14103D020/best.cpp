struct Float3_14103D020
{
    float x;
    float y;
    float z;
};

struct Source_14103D020
{
    char pad0[8];
    unsigned int nScale;                    // 0x08
};

void sub_000000014103FAD0(int* pOut);   // 0x000000014103FAD0

// Reads three integer components and returns them divided by the source's scale as floats.
// 0x000000014103D020
Float3_14103D020 sub_000000014103D020(Source_14103D020* pSource)
{
    int aValue[3];
    sub_000000014103FAD0(aValue);
    float fInverse = 1.0f / (float)pSource->nScale;
    Float3_14103D020 tResult;
    tResult.x = (float)aValue[0] * fInverse;
    tResult.y = (float)aValue[1] * fInverse;
    tResult.z = (float)aValue[2] * fInverse;
    return tResult;
}
