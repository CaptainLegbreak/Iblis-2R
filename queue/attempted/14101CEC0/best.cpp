struct Vec2_000000014101CEC0
{
    float x;
    float y;
    Vec2_000000014101CEC0() {}
    Vec2_000000014101CEC0(float fX, float fY) : x(fX), y(fY) {}
};

struct Id_000000014101CEC0
{
    int n;
};

struct Falloff_000000014101CEC0
{
    float fRadiusSq;             // 0x00
    float fInvRadius;            // 0x04
    Vec2_000000014101CEC0 vOffset;   // 0x08
    Id_000000014101CEC0 tIndex;  // 0x10
    int nState;                  // 0x14
    char aPad18[0x54 - 0x18];
    int nCount;                  // 0x54
    void Init(float fRadius, int nCount);
};

// 0x000000014101CEC0
void Falloff_000000014101CEC0::Init(float fRadius, int nNewCount)
{
    fRadiusSq = fRadius * fRadius;
    fInvRadius = 1.0f / fRadius;
    nState = 0;
    nCount = nNewCount;
    vOffset = Vec2_000000014101CEC0(0.0f, 0.0f);
    float fZero = 0.0f;
    tIndex = *(Id_000000014101CEC0*)&fZero;
}
