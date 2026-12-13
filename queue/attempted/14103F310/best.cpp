// Returns the mean point: the sum of the points scaled by 1 / count.
struct Vec2_14103F310
{
    Vec2_14103F310() {}
    Vec2_14103F310(float fX, float fY) { a[0] = fX; a[1] = fY; }
    float a[2];
    Vec2_14103F310& operator/=(float f) { float fInv = 1.0f / f; a[0] *= fInv; a[1] *= fInv; return *this; }
    Vec2_14103F310 operator/(float f) const { float fInv = 1.0f / f; return Vec2_14103F310(a[0] * fInv, a[1] * fInv); }
};

inline Vec2_14103F310 operator*(float f, const Vec2_14103F310& v) { return Vec2_14103F310(v.a[0] * f, v.a[1] * f); }

struct Points_14103F310
{
    Vec2_14103F310* pData;                  // 0x00
    unsigned int nCount;                    // 0x08
    int nFlags;                             // 0x0C
};

Vec2_14103F310 sub_000000014103FE20(const Points_14103F310* pPoints);   // 0x000000014103FE20
// iblis: differs the tree's void(void*) is a placeholder; the body returns the vector sum through a hidden pointer and reads the points from rdx

// 0x000000014103F310
Vec2_14103F310 sub_000000014103F310(const Points_14103F310* pPoints)
{
    return (1.0f / pPoints->nCount) * sub_000000014103FE20(pPoints);
}
