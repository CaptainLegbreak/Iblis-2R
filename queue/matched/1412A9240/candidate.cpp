// iblis: std:c++17
struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770
struct OutStream_1410AA330;
OutStream_1410AA330* sub_00000001410AA330(OutStream_1410AA330* pStream, int nValue);   // 0x00000001410AA330
struct Stream_141064240;
Stream_141064240* sub_0000000141064240(Stream_141064240* pStream, char nChar);   // 0x0000000141064240
// A number written with a width and a fill.
struct Padded_1412A9240
{
    const int* pValue;                      // 0x00
    int nFlags;                             // 0x08
    long long nWidth;                       // 0x10
    char cFill;                             // 0x18

    Padded_1412A9240(const int& n) : pValue(&n), nFlags(0), nWidth(2), cFill('0') {}
};
struct Stream_1412A9240;
Stream_1412A9240* sub_00000001412A9510(Stream_1412A9240* pStream, const Padded_1412A9240* pValue);   // 0x00000001412A9510
inline Stream_1412A9240& operator<<(Stream_1412A9240& t, int n) { return *reinterpret_cast<Stream_1412A9240*>(sub_00000001410AA330(reinterpret_cast<OutStream_1410AA330*>(&t), n)); }
inline Stream_1412A9240& operator<<(Stream_1412A9240& t, char c) { return *reinterpret_cast<Stream_1412A9240*>(sub_0000000141064240(reinterpret_cast<Stream_141064240*>(&t), c)); }
template <int N> inline Stream_1412A9240& operator<<(Stream_1412A9240& t, const char (&szText)[N]) { return *reinterpret_cast<Stream_1412A9240*>(sub_00000001402DD770(reinterpret_cast<sub_00000001402DD770_Stream*>(&t), szText, N - 1)); }
inline Stream_1412A9240& operator<<(Stream_1412A9240& t, const Padded_1412A9240& tValue) { return *sub_00000001412A9510(&t, &tValue); }
struct Seconds_1412A9240
{
    int n;                                  // 0x00
};

// Writes a time span: weeks and days when there are any, then hours, minutes and seconds.
// 0x00000001412A9240
Stream_1412A9240& sub_00000001412A9240(Stream_1412A9240& tStream, const Seconds_1412A9240& tSpan)
{
    int n = tSpan.n;
    if (tSpan.n >= 604800)
    {
        tStream << n / 604800 << "w ";
        n %= 604800;
    }
    if (tSpan.n >= 86400)
    {
        tStream << n / 86400 << "d ";
        n %= 86400;
    }
    tStream << Padded_1412A9240(n / 3600) << ':';
    n %= 3600;
    tStream << Padded_1412A9240(n / 60) << ':';
    n %= 60;
    tStream << Padded_1412A9240(n);
    return tStream;
}
