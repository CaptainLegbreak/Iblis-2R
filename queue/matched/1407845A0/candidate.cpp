extern "C" double __cdecl fabs(double x);
#pragma intrinsic(fabs)

// Fast atan2 approximation (z / (1 + 0.28 z^2)), within about 0.005 radians.
// 0x1407845A0
float sub_00000001407845A0(float fY, float fX)
{
    if (fX == 0.0f)
    {
        if (fY > 0.0f)
            return 1.5707964f;
        if (fY == 0.0f)
            return 0.0f;
        return -1.5707964f;
    }
    float fAtan;
    float fZ = fY / fX;
    if ((float)fabs(fZ) < 1.0f)
    {
        fAtan = fZ / (1.0f + 0.28f * fZ * fZ);
        if (fX < 0.0f)
        {
            if (fY < 0.0f)
                return fAtan - 3.1415927f;
            return fAtan + 3.1415927f;
        }
    }
    else
    {
        fAtan = 1.5707964f - fZ / (fZ * fZ + 0.28f);
        if (fY < 0.0f)
            return fAtan - 3.1415927f;
    }
    return fAtan;
}
