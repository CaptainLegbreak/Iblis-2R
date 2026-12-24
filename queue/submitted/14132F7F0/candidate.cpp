// iblis: std:c++17
struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60
struct OutStream_1407C1EE0;
OutStream_1407C1EE0* sub_00000001407C1EE0(OutStream_1407C1EE0* pStream, int nValue);   // 0x00000001407C1EE0
struct Stream_1410E8510;
Stream_1410E8510* sub_00000001410E8510(Stream_1410E8510* pStream, char nChar);   // 0x00000001410E8510
// A number written with a width and a fill.
struct Padded_14132F7F0
{
    const int* pValue;                      // 0x00
    int nFlags;                             // 0x08
    long long nWidth;                       // 0x10
    char cFill;                             // 0x18

    Padded_14132F7F0(const int& n) : pValue(&n), nFlags(0), nWidth(2), cFill('0') {}
};
struct Stream_14132F7F0;
Stream_14132F7F0* sub_000000014132FAC0(Stream_14132F7F0* pStream, const Padded_14132F7F0* pValue);   // 0x000000014132FAC0
inline Stream_14132F7F0& operator<<(Stream_14132F7F0& t, int n) { return *reinterpret_cast<Stream_14132F7F0*>(sub_00000001407C1EE0(reinterpret_cast<OutStream_1407C1EE0*>(&t), n)); }
inline Stream_14132F7F0& operator<<(Stream_14132F7F0& t, char c) { return *reinterpret_cast<Stream_14132F7F0*>(sub_00000001410E8510(reinterpret_cast<Stream_1410E8510*>(&t), c)); }
template <int N> inline Stream_14132F7F0& operator<<(Stream_14132F7F0& t, const char (&szText)[N]) { return *reinterpret_cast<Stream_14132F7F0*>(sub_0000000140326C60(reinterpret_cast<sub_0000000140326C60_Stream*>(&t), szText, N - 1)); }
inline Stream_14132F7F0& operator<<(Stream_14132F7F0& t, const Padded_14132F7F0& tValue) { return *sub_000000014132FAC0(&t, &tValue); }
struct Seconds_14132F7F0
{
    int n;                                  // 0x00
};

// Writes a time span: weeks and days when there are any, then hours, minutes and seconds.
// 0x000000014132F7F0
Stream_14132F7F0& sub_000000014132F7F0(Stream_14132F7F0& tStream, const Seconds_14132F7F0& tSpan)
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
    tStream << Padded_14132F7F0(n / 3600) << ':';
    n %= 3600;
    tStream << Padded_14132F7F0(n / 60) << ':';
    n %= 60;
    tStream << Padded_14132F7F0(n);
    return tStream;
}
