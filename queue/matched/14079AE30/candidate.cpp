// iblis: fp:fast
struct Vec4_14079AE30 { float x, y, z, w; };
__forceinline float P(const Vec4_14079AE30& v, const unsigned int i) { return (&v.x)[i]; }
// True when all four values are the same.
// 0x000000014079AE30
bool sub_000000014079AE30(const Vec4_14079AE30& a, const Vec4_14079AE30& b)
{
    for (unsigned int i = 0; i < 4; ++i)
        if (P(a, i) != P(b, i))
            return false;
    return true;
}
