// A solid's volume from its radii: the part over the first radius, plus the part over the third when there is one.
struct Solid_140FCB740
{
    char pad0[0x60];        // 0x00
    float fRadiusA;         // 0x60
    float fRadiusB;         // 0x64
    float fRadiusC;         // 0x68
};

extern const float g_0000000141735AE8;   // 0x0000000141735AE8
extern const float g_0000000141735EDC;   // 0x0000000141735EDC

// 0x0000000140FCB740
float sub_0000000140FCB740(const Solid_140FCB740* pShape)
{
    float fA = pShape->fRadiusA;
    float fC = pShape->fRadiusC;
    float fB = pShape->fRadiusB;
    float fVolume = fB * fA;
    fVolume *= fA * g_0000000141735AE8;
    if (fC > 0.0f)
    {
        float fHole = fB * fC;
        fHole *= fC * g_0000000141735EDC; fVolume += fHole;
    }
    return fVolume;
}
