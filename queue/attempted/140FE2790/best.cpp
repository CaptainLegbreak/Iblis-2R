// Capsule volume: cylinder plus sphere, minus the hollow inner part.
struct Capsule_140FE2790
{
    char aPad[0x60];
    float fRadius;                          // 0x60
    float fLength;                          // 0x64
    float fInnerRadius;                     // 0x68
};

static inline float CylinderVolume(float r, float h)
{
    return r * h * (r * 3.14159265f);
}

static inline float SphereVolume(float r)
{
    return r * r * (r * 4.18879020f);
}

// 0x0000000140FE2790
float sub_0000000140FE2790(const Capsule_140FE2790* pShape)
{
    float fSphere = SphereVolume(pShape->fRadius);
    float fCylinder = CylinderVolume(pShape->fRadius, pShape->fLength);
    if (pShape->fInnerRadius > 0.0f)
    {
        fCylinder -= CylinderVolume(pShape->fInnerRadius, pShape->fLength);
        fSphere -= SphereVolume(pShape->fInnerRadius);
    }
    return fCylinder + fSphere;
}
