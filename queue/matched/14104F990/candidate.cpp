struct Unk14104F990Vec
{
    float x, y, z;
};

struct Unk14104F990
{
    Unk14104F990Vec tStart;                 // 0x00
    Unk14104F990Vec tEnd;                   // 0x0C
    float fRadius;                          // 0x18

    Unk14104F990(const Unk14104F990Vec& tStart, const Unk14104F990Vec& tEnd, float fRadius);
};

// 0x000000014104F990
Unk14104F990::Unk14104F990(const Unk14104F990Vec& tStartIn, const Unk14104F990Vec& tEndIn, float fRadiusIn)
    : tStart(tStartIn), tEnd(tEndIn), fRadius(fRadiusIn)
{
}
