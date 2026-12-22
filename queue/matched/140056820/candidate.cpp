// A dynamic initializer: builds a bounding box from (-1,-1,-1) to (1,1,1) in its global and registers the global's
// destructor.
#include <new>

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D8170();   // 0x00000001415D8170

struct Vec3_1400356B0
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08

    Vec3_1400356B0();   // 0x00000001403264A0
    Vec3_1400356B0(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};
// iblis: differs the corner constructor is the shared do-nothing function at 0x1403264A0 (returns its argument)

// A corner value as the caller spells it (three floats in an array, no constructor).
struct Corner_140056820
{
    float v[3];
    Corner_140056820(float f) { for (int i = 0; i < 3; ++i) v[i] = f; }
};

inline Corner_140056820 operator-(const Corner_140056820& o) { Corner_140056820 r(0.0f); for (int i = 0; i < 3; ++i) r.v[i] = -o.v[i]; return r; }
struct Box_140056820
{
    Vec3_1400356B0 aCorner[2];              // 0x00

    Box_140056820(const Corner_140056820& tMin, const Corner_140056820& tMax)
    {
        *reinterpret_cast<Corner_140056820*>(&aCorner[0]) = tMin;
        *reinterpret_cast<Corner_140056820*>(&aCorner[1]) = tMax;
    }
};
extern Box_140056820 g_0000000142621B10;   // 0x0000000142621B10

// 0x0000000140056820
void sub_0000000140056820()
{
    Corner_140056820 tMax(1.0f);
    Corner_140056820 tMin = -tMax;
    new (&g_0000000142621B10) Box_140056820(tMin, tMax);
    atexit(sub_00000001415D8170);
}
