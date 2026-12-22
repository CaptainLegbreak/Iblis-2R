struct Vec3_14101CEC0
{
    float x, y, z;

    Vec3_14101CEC0() {}
    Vec3_14101CEC0(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};

// A spring on a vector: how hard it pulls, where to, and how.
struct Spring_14101CEC0
{
    float fSquared;                         // 0x00
    float fInverse;                         // 0x04
    Vec3_14101CEC0 tVelocity;               // 0x08
    int nState;                              // 0x14
    char unk0x18[0x3C];
    int nMode;                              // 0x54

    void Reset(float fRate, int nNewMode);
};

// 0x000000014101CEC0
void Spring_14101CEC0::Reset(float fRate, int nNewMode)
{
    fSquared = fRate * fRate;
    fInverse = 1.0f / fRate;
    tVelocity = Vec3_14101CEC0(0.0f, 0.0f, 0.0f);
    nState = 0;
    nMode = nNewMode;
}
