struct Capsule_0000000141066AE0
{
    char aPad[0x60];
    float fRadius;   // 0x60
    float fLength;   // 0x64
    float fCap;      // 0x68
    float GetArea() const;
};

static inline float SphereArea(float fR) { return fR * 12.566371f * fR; }

// 0x0000000141066AE0
float Capsule_0000000141066AE0::GetArea() const
{
    float fH = fCap;
    float fArea = SphereArea(fRadius);
    if (fH > 0.0f)
        fArea += SphereArea(fH);
    return (fRadius + fH) * 6.2831855f * fLength + fArea;
}
