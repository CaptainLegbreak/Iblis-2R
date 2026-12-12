// The C runtime's _copysign (statically linked; not found by library identity).
// 0x00000001415A0BB0
double sub_00000001415A0BB0(double x, double y)
{
    unsigned long long nX = *(unsigned long long*)&x;
    unsigned long long nY = *(unsigned long long*)&y;
    if ((long long)(nX ^ nY) < 0)
    {
        nX ^= 0x8000000000000000ull;
        x = *(double*)&nX;
    }
    return x;
}
