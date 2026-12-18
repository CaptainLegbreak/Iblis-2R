// The field of view in degrees for a focal length (mm) on a 24 mm frame: 2 * atan(24 / (2 * f)), in degrees.

extern "C" float __cdecl atanf(float x);

// 0x0000000140ED6220
float sub_0000000140ED6220(float fFocalLength)
{
    return 2.0f * atanf(24.0f / (2.0f * fFocalLength)) * 180.0f / 3.14159265f;
}
