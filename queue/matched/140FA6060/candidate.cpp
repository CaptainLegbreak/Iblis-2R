extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Scalar_140FA6060
{
    float fValue;

    Scalar_140FA6060() {}
    Scalar_140FA6060(float f) : fValue(f) {}
};

// What the spring pulls towards.
struct Target_140FA6060
{
    void* pObject;                          // 0x00

    void Clear() { memset(this, 0, sizeof(*this)); }
};

// A spring on one value: how hard it pulls, where to, and how.
struct Spring_140FA6060
{
    float fSquared;                         // 0x00
    float fInverse;                         // 0x04
    Scalar_140FA6060 tVelocity;                        // 0x08
    Target_140FA6060 tTarget;                          // 0x10
    char unk0x18[0x3C];
    int nMode;                              // 0x54

    void Reset(float fRate, int nNewMode);
};

// 0x0000000140FA6060
void Spring_140FA6060::Reset(float fRate, int nNewMode)
{
    tTarget.Clear();
    fSquared = fRate * fRate;
    fInverse = 1.0f / fRate;
    tVelocity = Scalar_140FA6060(0.0f);
    nMode = nNewMode;
}
