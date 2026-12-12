struct Object_0000000141075060 { char pad0[0x60]; float fRadius; float fHeight; float fDepth; };

inline float Term_0000000141075060(float fScale, float fValue)
{
    return fScale * fValue * (fValue * 12.566371f);
}

// 0x0000000141075060
float sub_0000000141075060(const Object_0000000141075060* pObject)
{
    float fRadius = pObject->fRadius;
    float fHeight = pObject->fHeight;
    float fDepth = pObject->fDepth;
    float fResult = Term_0000000141075060(fDepth, fRadius);
    if (fHeight > 0.0f)
        fResult += Term_0000000141075060(fDepth, fHeight);
    return fResult;
}
