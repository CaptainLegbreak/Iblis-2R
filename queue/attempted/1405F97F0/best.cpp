#include <new>

struct Vec3_1405F97F0
{
    float a[3];
};

// An optional value: copied by value into the assignment, so an empty source leaves the copy's value unset.
template <class T>
struct Optional_1405F97F0
{
    T tValue;
    bool bHasValue;

    Optional_1405F97F0() : bHasValue(false) {}
    Optional_1405F97F0(const Optional_1405F97F0& tOther) : bHasValue(false)
    {
        if (tOther.bHasValue)
        {
            new (&tValue) T(tOther.tValue);
            bHasValue = true;
        }
    }
    Optional_1405F97F0& operator=(Optional_1405F97F0 tOther)
    {
        if (tOther.bHasValue)
        {
            if (bHasValue)
                tValue = tOther.tValue;
            else
            {
                new (&tValue) T(tOther.tValue);
                bHasValue = true;
            }
        }
        else if (bHasValue)
            bHasValue = false;
        return *this;
    }
};

struct Block_1405F97F0
{
    unsigned char a[0x10C];
};

struct Quad_1405F97F0
{
    float a[4];
};

struct Settings_1405F97F0
{
    Block_1405F97F0 tBlock;                    // 0x000
    Optional_1405F97F0<Vec3_1405F97F0> tOpt;   // 0x10C
    Quad_1405F97F0 tQuad;                      // 0x11C
    int a12C[13];                              // 0x12C
    bool b160;                                 // 0x160
    bool b161;                                 // 0x161

    Settings_1405F97F0& operator=(const Settings_1405F97F0& tOther);
};

// Member-wise copy assignment.
// 0x00000001405F97F0
Settings_1405F97F0& Settings_1405F97F0::operator=(const Settings_1405F97F0& tOther)
{
    tBlock = tOther.tBlock;
    tOpt = tOther.tOpt;
    tQuad = tOther.tQuad;
    for (int i = 0; i < 13; ++i)
        a12C[i] = tOther.a12C[i];
    b160 = tOther.b160;
    b161 = tOther.b161;
    return *this;
}
