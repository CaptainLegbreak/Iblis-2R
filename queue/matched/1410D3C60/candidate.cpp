struct Unk1410D3C60Vec
{
    float x, y, z;
};

struct Unk1410D3C60
{
    Unk1410D3C60Vec tStart;                 // 0x00
    Unk1410D3C60Vec tEnd;                   // 0x0C
    float fRadius;                          // 0x18

    Unk1410D3C60(const Unk1410D3C60Vec& tStart, const Unk1410D3C60Vec& tEnd, float fRadius);
};

// 0x00000001410D3C60
Unk1410D3C60::Unk1410D3C60(const Unk1410D3C60Vec& tStartIn, const Unk1410D3C60Vec& tEndIn, float fRadiusIn)
    : tStart(tStartIn), tEnd(tEndIn), fRadius(fRadiusIn)
{
}
