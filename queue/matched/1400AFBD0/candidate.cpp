// Written from the disassembly.

extern "C" double fabs(double);
extern "C" float fabsf(float);
#pragma intrinsic(fabs)

// 0x00000001400AFBD0
float sub_00000001400AFBD0(float f)
{
    return (float)fabs(f);
}
