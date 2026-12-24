// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141311330() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141311330(const Text_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_141311330()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};

// The value that a setting starts with.
struct Value_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_141311330() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Value_141311330(const Value_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Value_141311330()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};
struct ConfigVar_141311330;
struct Registry_141311330
{
    void sub_000000014129ACC0(const Text_141311330& tName, const Text_141311330& tDescription, Value_141311330 tDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129ACC0
    void sub_000000014129A080(const Text_141311330& tName, const Text_141311330& tDescription, unsigned int nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129A080
    void sub_000000014129A7F0(const Text_141311330& tName, const Text_141311330& tDescription, double fDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129A7F0
    void sub_000000014129AA90(const Text_141311330& tName, const Text_141311330& tDescription, bool bDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129AA90
    void sub_0000000141299620(const Text_141311330& tName, const Text_141311330& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x0000000141299620
    void sub_000000014129AF00(const Text_141311330& tName, const Text_141311330& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129AF00
};
void* sub_00000001412959D0();   // 0x00000001412959D0
// iblis: differs the others pass a pointer that it does not read
struct State_141311330;
// A setting that is looked up by name.
struct ConfigVar_141311330
{
    State_141311330* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_141311330(const Text_141311330& tName, Value_141311330 tDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129ACC0(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const unsigned int& nDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129A080(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const double& fDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129A7F0(tName, tDescription, fDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const bool& bDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129AA90(tName, tDescription, bDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const unsigned long long& nDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_0000000141299620(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const long long& nDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129AF00(tName, tDescription, nDefault, nFlags, this);
    }
};
extern const char g_000000014170C398[];   // 0x000000014170C398
// The build's own strings, kept in one place.
extern const char g_0000000141715A98[17];   // 0x0000000141715A98
extern const char g_0000000141715A8C[6];   // 0x0000000141715A8C
extern const char g_0000000141715A70[27];   // 0x0000000141715A70

__forceinline Value_141311330 BuildText(const char* szText, unsigned long long nLength) { return Value_141311330(szText, *szText ? nLength : 0); }

// A date and time of day.
struct DateTime_14130A3A0
{
    int year, month, day, hour, minute, second, microsecond, weekday;

    __forceinline DateTime_14130A3A0(int nYear, int nMonth, int nDay, int nHour, int nMinute, int nSecond)
        : year(nYear), month(nMonth), day(nDay), hour(nHour), minute(nMinute), second(nSecond), microsecond(0), weekday(0) {}
};
bool sub_000000014130A3A0(const DateTime_14130A3A0* pTime, unsigned long long* pMicroseconds);   // 0x000000014130A3A0
// Microseconds since 1970.
__forceinline long long ToTime(const DateTime_14130A3A0& tDate)
{
    unsigned long long nTime;
    sub_000000014130A3A0(&tDate, &nTime);
    return nTime;
}
// What this build is, as settings that can be looked at.
struct BuildInfo
{
    const void* pVtbl;                      // 0x00
    ConfigVar_141311330 tNumber;            // 0x08
    ConfigVar_141311330 tBranch;            // 0x18
    ConfigVar_141311330 tArchitecture;      // 0x28
    ConfigVar_141311330 tPlatform;          // 0x38
    ConfigVar_141311330 tType;              // 0x48
    ConfigVar_141311330 tRepository;        // 0x58
    ConfigVar_141311330 tOptions;           // 0x68
    ConfigVar_141311330 tNumberInt;         // 0x78
    ConfigVar_141311330 tTime;              // 0x88

    BuildInfo();
};

// 0x00000001412BC900
BuildInfo::BuildInfo()
    : pVtbl(g_000000014170C398),
      tNumber(Text_141311330("Build.Number", 12), BuildText(g_0000000141715A98, 16), Text_141311330("", 0), 0x14),
      tBranch(Text_141311330("Build.Branch", 12), BuildText(g_0000000141715A8C, 5), Text_141311330("", 0), 0x14),
      tArchitecture(Text_141311330("Build.Architecture", 18), Value_141311330("x86_64", 6), Text_141311330("", 0), 0x14),
      tPlatform(Text_141311330("Build.Platform", 14), Value_141311330("win32", 5), Text_141311330("", 0), 0x14),
      tType(Text_141311330("Build.Type", 10), Value_141311330("DEBUG", 5), Text_141311330("", 0), 0x14),
      tRepository(Text_141311330("Build.Repository", 16), BuildText(g_0000000141715A70, 26), Text_141311330("", 0), 0x14),
      tOptions(Text_141311330("Build.Options", 13), Value_141311330("", 0), Text_141311330("", 0), 0x14),
      tNumberInt(Text_141311330("Build.Number.Int", 16), 95032u, Text_141311330("", 0), 0x14),
      tTime(Text_141311330("Build.Time", 10), ToTime(DateTime_14130A3A0(2026, 10, 20, 17, 59, 21)), Text_141311330("", 0), 0x14)
{
}
