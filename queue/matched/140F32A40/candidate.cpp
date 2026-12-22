struct Vec2_140F32A40
{
    float x, y;
    Vec2_140F32A40() {}
    Vec2_140F32A40(float fX, float fY) : x(fX), y(fY) {}
    // Component-wise this * vScale + vAdd.
    Vec2_140F32A40 MulAdd(const Vec2_140F32A40& vScale, const Vec2_140F32A40& vAdd) const;
};

static __forceinline Vec2_140F32A40 Pass(Vec2_140F32A40 v) { return v; }

// 0x0000000140F32A40
Vec2_140F32A40 Vec2_140F32A40::MulAdd(const Vec2_140F32A40& vScale, const Vec2_140F32A40& vAdd) const
{
    return Pass(Vec2_140F32A40(vScale.x * x + vAdd.x, vScale.y * y + vAdd.y));
}
