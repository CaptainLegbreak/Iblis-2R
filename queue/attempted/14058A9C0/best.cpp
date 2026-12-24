#include <new>

struct Vec3_14058A9C0
{
    float a[3];
};

// An optional value: copied by value into the assignment, so an empty source leaves the copy's value unset.
template <class T>
struct Optional_14058A9C0
{
    T tValue;
    bool bHasValue;

    Optional_14058A9C0() : bHasValue(false) {}
    Optional_14058A9C0(const Optional_14058A9C0& tOther) : bHasValue(false)
    {
        if (tOther.bHasValue)
        {
            new (&tValue) T(tOther.tValue);
            bHasValue = true;
        }
    }
    Optional_14058A9C0& operator=(Optional_14058A9C0 tOther)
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

struct Block_14058A9C0
{
    unsigned char a[0x10C];
};

struct Quad_14058A9C0
{
    float a[4];
};

struct Settings_14058A9C0
{
    Block_14058A9C0 tBlock;                    // 0x000
    Optional_14058A9C0<Vec3_14058A9C0> tOpt;   // 0x10C
    Quad_14058A9C0 tQuad;                      // 0x11C
    int a12C[13];                              // 0x12C
    bool b160;                                 // 0x160
    bool b161;                                 // 0x161

    Settings_14058A9C0& operator=(const Settings_14058A9C0& tOther);
};

// Member-wise copy assignment.
// 0x000000014058A9C0
Settings_14058A9C0& Settings_14058A9C0::operator=(const Settings_14058A9C0& tOther)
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
