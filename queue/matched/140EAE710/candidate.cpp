struct Vec2_140EAE710
{
    float x, y;
    Vec2_140EAE710() {}
    Vec2_140EAE710(float fX, float fY) : x(fX), y(fY) {}
    // Component-wise this * vScale + vAdd.
    Vec2_140EAE710 MulAdd(const Vec2_140EAE710& vScale, const Vec2_140EAE710& vAdd) const;
};

static __forceinline Vec2_140EAE710 Pass(Vec2_140EAE710 v) { return v; }

// 0x0000000140EAE710
Vec2_140EAE710 Vec2_140EAE710::MulAdd(const Vec2_140EAE710& vScale, const Vec2_140EAE710& vAdd) const
{
    return Pass(Vec2_140EAE710(vScale.x * x + vAdd.x, vScale.y * y + vAdd.y));
}
