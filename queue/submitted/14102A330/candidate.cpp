extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Scalar_14102A330
{
    float fValue;

    Scalar_14102A330() {}
    Scalar_14102A330(float f) : fValue(f) {}
};

// What the spring pulls towards.
struct Target_14102A330
{
    void* pObject;                          // 0x00

    void Clear() { memset(this, 0, sizeof(*this)); }
};

// A spring on one value: how hard it pulls, where to, and how.
struct Spring_14102A330
{
    float fSquared;                         // 0x00
    float fInverse;                         // 0x04
    Scalar_14102A330 tVelocity;                        // 0x08
    Target_14102A330 tTarget;                          // 0x10
    char unk0x18[0x3C];
    int nMode;                              // 0x54

    void Reset(float fRate, int nNewMode);
};

// 0x000000014102A330
void Spring_14102A330::Reset(float fRate, int nNewMode)
{
    tTarget.Clear();
    fSquared = fRate * fRate;
    fInverse = 1.0f / fRate;
    tVelocity = Scalar_14102A330(0.0f);
    nMode = nNewMode;
}
