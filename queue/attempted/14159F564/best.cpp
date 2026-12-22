int _raise_exc_ex(int, int, int, int, long long, long long, int);
// 0x000000014159F564
int _raise_exc(int a, int b, int c, int d, long long e, long long f)
{
    return _raise_exc_ex(a, b, c, d, e, f, 0);
}
