// Written from the disassembly.

extern "C" double fabs(double);
extern "C" float fabsf(float);
#pragma intrinsic(fabs)

namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001400AFBD0
__declspec(noinline) float sub_00000001400AFBD0(float f)
{
    return (float)fabs(f);
}
}

struct Vec4_140E909A0
{
    float x, y, z, w;
};


// 0x0000000140E909A0
Vec4_140E909A0* sub_0000000140E909A0(Vec4_140E909A0* pOut, const Vec4_140E909A0* pIn)
{
    pOut->x = sub_00000001400AFBD0(pIn->x);
    pOut->y = sub_00000001400AFBD0(pIn->y);
    pOut->z = sub_00000001400AFBD0(pIn->z);
    pOut->w = sub_00000001400AFBD0(pIn->w);
    return pOut;
}
