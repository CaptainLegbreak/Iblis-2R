extern "C" int abs(int);
#pragma intrinsic(abs)
template <class T, int N> struct Array_140E84610
{
    T a[N];
    __forceinline const T& operator[](unsigned long long i) const { return a[i]; }
};
typedef Array_140E84610<Array_140E84610<signed char, 2>, 16> Signs_140E84610;
typedef Array_140E84610<Array_140E84610<unsigned char, 2>, 16> Places_140E84610;
typedef Array_140E84610<Array_140E84610<int, 3>, 16> Conventions_140E84610;   // the count is not known
struct Axes_140E84610
{
    int a[3];                               // 1-based source axis per output axis, negative to flip it
    __forceinline Axes_140E84610() {}
    __forceinline Axes_140E84610(int nX, int nY, int nZ) { a[0] = nX; a[1] = nY; a[2] = nZ; }
    __forceinline int& operator[](unsigned int i) { return a[i]; }
};
extern const Signs_140E84610 g_00000001415E6948;    // 0x00000001415E6948
extern const Places_140E84610 g_00000001415E6920;   // 0x00000001415E6920
extern Conventions_140E84610 g_0000000141C37830;    // 0x0000000141C37830
// iblis: differs its other users read one number of a row; this function reads whole rows through an array class, which decides how the row address is formed
// Which axis goes where between two axis conventions. The first four share x, so tables give y and z; the others come
// from each convention's own axes.
// 0x0000000140E84610
Axes_140E84610 sub_0000000140E84610(int nFrom, int nTo, bool bKeepSign)
{
    if (nFrom < 4 && nTo < 4)
    {
        const int k = nTo + nFrom * 4;
        const signed char* pSign = &g_00000001415E6948[k][0];
        const unsigned char* pPlace = &g_00000001415E6920[k][0];
        return Axes_140E84610(1, (pPlace[0] + 1) * pSign[0], (pPlace[1] + 1) * pSign[1]);
    }
    Axes_140E84610 tResult;
    const Array_140E84610<int, 3>& tFrom = g_0000000141C37830[nFrom];
    const Array_140E84610<int, 3>& tTo = g_0000000141C37830[nTo];
    int aPlace[3];
    for (int i = 0; i < 3; ++i)
        aPlace[i] = abs(tTo[i]);
    for (int i = 0; i < 3; ++i)
        aPlace[i] -= 1;
    if (bKeepSign)
    {
        for (int i = 0; i < 3; ++i)
        {
            const int nAxis = tFrom[i];
            tResult[aPlace[i]] = abs(nAxis);
        }
    }
    else
    {
        const int aSign[3] = {tTo[0] < 0 ? -1 : 1, tTo[1] < 0 ? -1 : 1, tTo[2] < 0 ? -1 : 1};
        for (int i = 0; i < 3; ++i)
            tResult[aPlace[i]] = aSign[i] * tFrom[i];
    }
    return tResult;
}
