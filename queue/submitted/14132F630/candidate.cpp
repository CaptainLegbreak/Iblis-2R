// Reads a point in time written as "1970-01-02 03:04:05.006" (local fields in a stream) into microseconds since 1970.
struct StringStream_141326770;
StringStream_141326770* sub_00000001411695E0(StringStream_141326770* pStream, int* pValue);   // 0x00000001411695E0
// iblis: differs it returns the stream (rax is used), as operator>> does
struct InStream_141327CC0
{
    int Peek();   // 0x0000000141327CC0
};
struct IStream_14132F9D0;
int sub_000000014132F9D0(IStream_14132F9D0* pThis);   // 0x000000014132F9D0
struct SystemTime
{
    unsigned short wYear;
    unsigned short wMonth;
    unsigned short wDayOfWeek;
    unsigned short wDay;
    unsigned short wHour;
    unsigned short wMinute;
    unsigned short wSecond;
    unsigned short wMilliseconds;
};
struct FileTime
{
    unsigned int dwLow;
    unsigned int dwHigh;
};
extern "C" __declspec(dllimport) int SystemTimeToFileTime(const SystemTime* pSystemTime, FileTime* pFileTime);
struct Fields_14132F630
{
    int nYear = 1970;
    int nMonth = 1;
    int nDay = 1;
    int nHour = 0;
    int nMinute = 0;
    int nSecond = 0;
    int nMicrosecond = 0;
    int nDayOfWeek = 0;
};
template<char C> static __forceinline StringStream_141326770* Skip(StringStream_141326770* pStream)
{
    if (((InStream_141327CC0*)pStream)->Peek() == C)
        sub_000000014132F9D0((IStream_14132F9D0*)pStream);
    return pStream;
}
struct Clock_14132F630;

// 0x000000014132F630
Clock_14132F630* sub_000000014132F630(Clock_14132F630* pStream, unsigned long long* pTime)
{
    StringStream_141326770* p = (StringStream_141326770*)pStream;
    Fields_14132F630 t;
    p = Skip<'-'>(sub_00000001411695E0(p, &t.nYear));
    p = Skip<'-'>(sub_00000001411695E0(p, &t.nMonth));
    p = Skip<' '>(sub_00000001411695E0(p, &t.nDay));
    p = Skip<':'>(sub_00000001411695E0(p, &t.nHour));
    p = Skip<':'>(sub_00000001411695E0(p, &t.nMinute));
    p = Skip<'.'>(sub_00000001411695E0(p, &t.nSecond));
    sub_00000001411695E0(p, &t.nMicrosecond);
    SystemTime tSystem;
    tSystem.wYear = (unsigned short)t.nYear;
    tSystem.wMonth = (unsigned short)t.nMonth;
    tSystem.wDay = (unsigned short)t.nDay;
    tSystem.wDayOfWeek = (unsigned short)t.nDayOfWeek;
    tSystem.wHour = (unsigned short)t.nHour;
    tSystem.wMinute = (unsigned short)t.nMinute;
    tSystem.wSecond = (unsigned short)t.nSecond;
    tSystem.wMilliseconds = (unsigned short)(t.nMicrosecond / 1000);
    FileTime tFile;
    if (SystemTimeToFileTime(&tSystem, &tFile))
        *pTime = (*(unsigned long long*)&tFile - 116444736000000000ull) / 10;
    return pStream;
}
