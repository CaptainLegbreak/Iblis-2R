// 0x00000001415A0BB0
double sub_00000001415A0BB0(double x, double y)
{
    volatile union // volatile keeps all double/int64 bitcasts in one home slot
    {
        double d;
        long long i;
    } u;
    u.d = x;
    long long nX = u.i;
    u.d = y;
    long long nY = u.i;
    if ((nY ^ nX) < 0)
    {
        u.i = nX ^ 0x8000000000000000LL;
        return u.d;
    }
    return x;
}
