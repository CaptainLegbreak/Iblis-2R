// A solid's volume from its radii: the part over the first radius, plus the part over the third when there is one.
struct Solid_14104FA10
{
    char pad0[0x60];        // 0x00
    float fRadiusA;         // 0x60
    float fRadiusB;         // 0x64
    float fRadiusC;         // 0x68
};

extern const float g_00000001418227A8;   // 0x00000001418227A8
extern const float g_0000000141822B9C;   // 0x0000000141822B9C

// 0x000000014104FA10
float sub_000000014104FA10(const Solid_14104FA10* pShape)
{
    float fA = pShape->fRadiusA;
    float fC = pShape->fRadiusC;
    float fB = pShape->fRadiusB;
    float fVolume = fB * fA;
    fVolume *= fA * g_00000001418227A8;
    if (fC > 0.0f)
    {
        float fHole = fB * fC;
        fHole *= fC * g_0000000141822B9C; fVolume += fHole;
    }
    return fVolume;
}
