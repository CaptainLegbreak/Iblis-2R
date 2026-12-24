// A dynamic initializer: builds a bounding box from (-1,-1,-1) to (1,1,1) in its global and registers the global's
// destructor.
#include <new>

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141549950();   // 0x0000000141549950

struct Vec3_140035600
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08

    Vec3_140035600();   // 0x00000001402DCFB0
    Vec3_140035600(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};
// iblis: differs the corner constructor is the shared do-nothing function at 0x1402DCFB0 (returns its argument)

// A corner value as the caller spells it (three floats in an array, no constructor).
struct Corner_140056720
{
    float v[3];
    Corner_140056720(float f) { for (int i = 0; i < 3; ++i) v[i] = f; }
};

inline Corner_140056720 operator-(const Corner_140056720& o) { Corner_140056720 r(0.0f); for (int i = 0; i < 3; ++i) r.v[i] = -o.v[i]; return r; }
struct Box_140056720
{
    Vec3_140035600 aCorner[2];              // 0x00

    Box_140056720(const Corner_140056720& tMin, const Corner_140056720& tMax)
    {
        *reinterpret_cast<Corner_140056720*>(&aCorner[0]) = tMin;
        *reinterpret_cast<Corner_140056720*>(&aCorner[1]) = tMax;
    }
};
extern Box_140056720 g_0000000142531FB0;   // 0x0000000142531FB0

// 0x0000000140056720
void sub_0000000140056720()
{
    Corner_140056720 tMax(1.0f);
    Corner_140056720 tMin = -tMax;
    new (&g_0000000142531FB0) Box_140056720(tMin, tMax);
    atexit(sub_0000000141549950);
}
