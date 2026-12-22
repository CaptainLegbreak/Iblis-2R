extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Vec3_14102A280
{
    float x, y, z;

    Vec3_14102A280() {}
    Vec3_14102A280(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};

// What the spring pulls towards.
struct Target_14102A280
{
    void* pObject;                          // 0x00

    void Clear() { memset(this, 0, sizeof(*this)); }
};

// A spring on a vector: how hard it pulls, where to, and how.
struct Spring_14102A280
{
    float fSquared;                         // 0x00
    float fInverse;                         // 0x04
    Vec3_14102A280 tVelocity;               // 0x08
    char unk0x14[0xC];
    Target_14102A280 tTarget;                          // 0x20
    char unk0x28[0x3C];
    int nMode;                              // 0x64

    void Reset(float fRate, int nNewMode);
};

// 0x000000014102A280
void Spring_14102A280::Reset(float fRate, int nNewMode)
{
    fSquared = fRate * fRate;
    fInverse = 1.0f / fRate;
    tVelocity = Vec3_14102A280(0.0f, 0.0f, 0.0f);
    nMode = nNewMode;
    tTarget.Clear();
}
