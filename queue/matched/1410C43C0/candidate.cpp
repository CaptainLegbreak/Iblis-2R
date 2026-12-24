// Fills an entry: resets its name and its sub-record, then sets the id, the name (from the info), the time in
// microseconds since 1970, the kind, a second text, a value and the info's flags.
struct D2FileTimeStrc{unsigned long dwLowDateTime,dwHighDateTime;};
union ULARGE_INTEGER{struct{unsigned long LowPart,HighPart;};unsigned long long QuadPart;};
typedef void(*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868; // 0x0000000141C2D868
extern "C" unsigned long long __cdecl strlen(const char*);
struct String_1400357E0;
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount);   // 0x00000001400648B0
void sub_00000001410DCB00(void* pString);   // 0x00000001410DCB00
void sub_0000000140C04AF0(void* pRecord);   // 0x0000000140C04AF0
// iblis: differs the verified tree has it as a constructor; this unit only knows the storage

inline unsigned long long Length_1410C43C0(const char* sz)
{
    return *sz ? strlen(sz) : 0;
}
struct String_1410C43C0
{
    char aData[0x28];
    void Assign(const char* sz) { sub_00000001400648B0((String_1400357E0*)this, sz, Param2_1400648B0{ Length_1410C43C0(sz) }); }
};

struct Info_1410C43C0
{
    const char* szName;                     // 0x00
    char pad08[4];
    int nFlags;                             // 0x0C
};

struct Entry_1410C43C0
{
    int nId;                                // 0x00
    char pad04[4];
    String_1410C43C0 tName;                 // 0x08
    long long nTime;                        // 0x30
    int nKind;                              // 0x38
    char pad3C[4];
    String_1410C43C0 tText;                 // 0x40
    int nValue;                             // 0x68
    char pad6C[0x98 - 0x6C];
    int nFlags;                             // 0x98
    char pad9C[4];
    char tRecord[8];                        // 0xA0
    Entry_1410C43C0* sub_00000001410C43C0(int nId, const Info_1410C43C0& tInfo, int nKind, const char* szText, int nValue);
};

inline long long TimeMicroseconds_1410C43C0()
{
    D2FileTimeStrc ft;
    g_0000000141C2D868(&ft);
    ULARGE_INTEGER stamp;
    stamp.HighPart = ft.dwHighDateTime;
    stamp.LowPart = ft.dwLowDateTime;
    long long nanos = (long long)(stamp.QuadPart * 100ull + 0x5e6684f4b3960000ull);
    return nanos / 1000;
}

// 0x00000001410C43C0
Entry_1410C43C0* Entry_1410C43C0::sub_00000001410C43C0(int nId_, const Info_1410C43C0& tInfo, int nKind_, const char* szText, int nValue_)
{
    // non-original: the body in a lambda, which gives the original's order of address computations
    auto fnBody = [&]() -> Entry_1410C43C0* {
    sub_00000001410DCB00(&tName);
    sub_0000000140C04AF0(tRecord);
    nId = nId_;
    tName.Assign(tInfo.szName);
    nTime = TimeMicroseconds_1410C43C0();
    nKind = nKind_;
    tText.Assign(szText);
    nValue = nValue_;
    nFlags = tInfo.nFlags;
    return this;
}; return fnBody(); }
