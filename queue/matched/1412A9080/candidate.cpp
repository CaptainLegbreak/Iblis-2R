// Reads a point in time written as "1970-01-02 03:04:05.006" (local fields in a stream) into microseconds since 1970.
struct StringStream_1412A01C0;
StringStream_1412A01C0* sub_00000001410E5130(StringStream_1412A01C0* pStream, int* pValue);   // 0x00000001410E5130
// iblis: differs it returns the stream (rax is used), as operator>> does
struct InStream_1412A1710
{
    int Peek();   // 0x00000001412A1710
};
struct IStream_1412A9420;
int sub_00000001412A9420(IStream_1412A9420* pThis);   // 0x00000001412A9420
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
struct Fields_1412A9080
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
template<char C> static __forceinline StringStream_1412A01C0* Skip(StringStream_1412A01C0* pStream)
{
    if (((InStream_1412A1710*)pStream)->Peek() == C)
        sub_00000001412A9420((IStream_1412A9420*)pStream);
    return pStream;
}
struct Clock_1412A9080;

// 0x00000001412A9080
Clock_1412A9080* sub_00000001412A9080(Clock_1412A9080* pStream, unsigned long long* pTime)
{
    StringStream_1412A01C0* p = (StringStream_1412A01C0*)pStream;
    Fields_1412A9080 t;
    p = Skip<'-'>(sub_00000001410E5130(p, &t.nYear));
    p = Skip<'-'>(sub_00000001410E5130(p, &t.nMonth));
    p = Skip<' '>(sub_00000001410E5130(p, &t.nDay));
    p = Skip<':'>(sub_00000001410E5130(p, &t.nHour));
    p = Skip<':'>(sub_00000001410E5130(p, &t.nMinute));
    p = Skip<'.'>(sub_00000001410E5130(p, &t.nSecond));
    sub_00000001410E5130(p, &t.nMicrosecond);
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
