struct V2 { float x, y; V2(float ax, float ay) : x(ax), y(ay) {} };
inline float Min(float a, float b) { return a < b ? a : b; }
inline V2 MinV(const V2& a, const V2& b) { return V2(Min(a.x, b.x), Min(a.y, b.y)); }

// 0x00000001410338F0
V2 sub_00000001410338F0(const V2& a, const V2& b)
{
    return MinV(a, b);
}
