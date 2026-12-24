// iblis: std:c++17
// Writes a time as a calendar date, as far as the flags ask for it.
struct Stream_1410E8510;
Stream_1410E8510* sub_00000001410E8510(Stream_1410E8510* pStream, char nChar);   // 0x00000001410E8510
struct sub_0000000140326C60_Stream;
struct Padded_14132FAC0
{
    const int* pValue;                      // 0x00
    int nFlags;                             // 0x08
    long long nWidth;                       // 0x10
    char nFill;                             // 0x18

    Padded_14132FAC0(const int& n, long long nTheWidth, char nTheFill) : pValue(&n), nFlags(0), nWidth(nTheWidth), nFill(nTheFill) {}
};
sub_0000000140326C60_Stream* sub_000000014132FAC0(sub_0000000140326C60_Stream* pStream, const Padded_14132FAC0& tPadded);   // 0x000000014132FAC0
// iblis: differs the others declare it as Stream_14132F7F0*(Stream_14132F7F0*,Padded_14132F7F0 const*), this function needs the members
struct Calendar_13992D0
{
    int year, month, day, hour, minute, second, microsecond, weekday;

    Calendar_13992D0() : year(1970), month(1), day(1), hour(0), minute(0), second(0), microsecond(0), weekday(0) {}
};
void sub_00000001413992D0(const unsigned long long* pTime, Calendar_13992D0* pResult);   // 0x00000001413992D0
extern "C" __declspec(dllimport) int __stdcall FileTimeToLocalFileTime(const unsigned long long* pTime, unsigned long long* pLocal);

struct Shown_14132F3F0
{
    unsigned long long nTime;               // 0x00  microseconds since 1970
    unsigned int nParts : 3;                // 0x08
    unsigned int nUnused : 1;
    unsigned int bLocal : 1;
};
inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, char c)
{
    return *reinterpret_cast<sub_0000000140326C60_Stream*>(sub_00000001410E8510(reinterpret_cast<Stream_1410E8510*>(&tStream), c));
}
inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const Padded_14132FAC0& t) { return *sub_000000014132FAC0(&tStream, t); }

inline Calendar_13992D0 ToCalendar_14132F3F0(const Shown_14132F3F0& tShown)
{
    unsigned long long nTime = tShown.nTime;
    if (tShown.bLocal)
    {
        nTime = (nTime + 11644473600000000ull) * 10;
        unsigned long long nLocal;
        FileTimeToLocalFileTime(&nTime, &nLocal);
        nTime = (nLocal - 116444736000000000ull) / 10;
    }
    Calendar_13992D0 t;
    sub_00000001413992D0(&nTime, &t);
    return t;
}
// 0x000000014132F3F0
sub_0000000140326C60_Stream* sub_000000014132F3F0(sub_0000000140326C60_Stream* pStream, const Shown_14132F3F0& tShown)
{
    const Calendar_13992D0 t = ToCalendar_14132F3F0(tShown);
    if (tShown.nParts >= 1)
        *pStream << Padded_14132FAC0(t.year, 0, ' ');
    if (tShown.nParts >= 2)
        *pStream << '-' << Padded_14132FAC0(t.month, 2, '0');
    if (tShown.nParts >= 3)
        *pStream << '-' << Padded_14132FAC0(t.day, 2, '0');
    if (tShown.nParts >= 4)
        *pStream << ' ' << Padded_14132FAC0(t.hour, 2, '0');
    if (tShown.nParts >= 5)
        *pStream << ':' << Padded_14132FAC0(t.minute, 2, '0');
    if (tShown.nParts >= 6)
        *pStream << ':' << Padded_14132FAC0(t.second, 2, '0');
    if (tShown.nParts >= 7)
        *pStream << '.' << Padded_14132FAC0(t.microsecond / 1000, 3, '0');
    return pStream;
}
