// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1413A0190() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_1413A0190(const Text_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_1413A0190()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};

// The value that a setting starts with.
struct Value_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_1413A0190() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Value_1413A0190(const Value_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Value_1413A0190()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};
struct ConfigVar_1413A0190;
struct Registry_1413A0190
{
    void sub_0000000141321270(const Text_1413A0190& tName, const Text_1413A0190& tDescription, Value_1413A0190 tDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141321270
    void sub_0000000141320630(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned int nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141320630
    void sub_0000000141320DA0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, double fDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141320DA0
    void sub_0000000141321040(const Text_1413A0190& tName, const Text_1413A0190& tDescription, bool bDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141321040
    void sub_000000014131FBD0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x000000014131FBD0
    void sub_00000001413214B0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x00000001413214B0
};
void* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs the others pass a pointer that it does not read
struct State_1413A0190;
// A setting that is looked up by name.
struct ConfigVar_1413A0190
{
    State_1413A0190* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, Value_1413A0190 tDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141321270(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const unsigned int& nDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141320630(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const double& fDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141320DA0(tName, tDescription, fDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const bool& bDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141321040(tName, tDescription, bDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const unsigned long long& nDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_000000014131FBD0(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const long long& nDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_00000001413214B0(tName, tDescription, nDefault, nFlags, this);
    }
};
extern const char g_00000001417F9950[];   // 0x00000001417F9950
// The build's own strings, kept in one place.
extern const char g_0000000141802A70[17];   // 0x0000000141802A70
extern const char g_0000000141802A84[6];   // 0x0000000141802A84
extern const char g_0000000141802A50[27];   // 0x0000000141802A50

__forceinline Value_1413A0190 BuildText(const char* szText, unsigned long long nLength) { return Value_1413A0190(szText, *szText ? nLength : 0); }

// A date and time of day.
struct DateTime_141399200
{
    int year, month, day, hour, minute, second, microsecond, weekday;

    __forceinline DateTime_141399200(int nYear, int nMonth, int nDay, int nHour, int nMinute, int nSecond)
        : year(nYear), month(nMonth), day(nDay), hour(nHour), minute(nMinute), second(nSecond), microsecond(0), weekday(0) {}
};
bool sub_0000000141399200(const DateTime_141399200* pTime, unsigned long long* pMicroseconds);   // 0x0000000141399200
// Microseconds since 1970.
__forceinline long long ToTime(const DateTime_141399200& tDate)
{
    unsigned long long nTime;
    sub_0000000141399200(&tDate, &nTime);
    return nTime;
}
// What this build is, as settings that can be looked at.
struct BuildInfo
{
    const void* pVtbl;                      // 0x00
    ConfigVar_1413A0190 tNumber;            // 0x08
    ConfigVar_1413A0190 tBranch;            // 0x18
    ConfigVar_1413A0190 tArchitecture;      // 0x28
    ConfigVar_1413A0190 tPlatform;          // 0x38
    ConfigVar_1413A0190 tType;              // 0x48
    ConfigVar_1413A0190 tRepository;        // 0x58
    ConfigVar_1413A0190 tOptions;           // 0x68
    ConfigVar_1413A0190 tNumberInt;         // 0x78
    ConfigVar_1413A0190 tTime;              // 0x88

    BuildInfo();
};

// 0x00000001413433A0
BuildInfo::BuildInfo()
    : pVtbl(g_00000001417F9950),
      tNumber(Text_1413A0190("Build.Number", 12), BuildText(g_0000000141802A70, 16), Text_1413A0190("", 0), 0x14),
      tBranch(Text_1413A0190("Build.Branch", 12), BuildText(g_0000000141802A84, 5), Text_1413A0190("", 0), 0x14),
      tArchitecture(Text_1413A0190("Build.Architecture", 18), Value_1413A0190("x86_64", 6), Text_1413A0190("", 0), 0x14),
      tPlatform(Text_1413A0190("Build.Platform", 14), Value_1413A0190("win32", 5), Text_1413A0190("", 0), 0x14),
      tType(Text_1413A0190("Build.Type", 10), Value_1413A0190("DEBUG", 5), Text_1413A0190("", 0), 0x14),
      tRepository(Text_1413A0190("Build.Repository", 16), BuildText(g_0000000141802A50, 26), Text_1413A0190("", 0), 0x14),
      tOptions(Text_1413A0190("Build.Options", 13), Value_1413A0190("", 0), Text_1413A0190("", 0), 0x14),
      tNumberInt(Text_1413A0190("Build.Number.Int", 16), 95032u, Text_1413A0190("", 0), 0x14),
      tTime(Text_1413A0190("Build.Time", 10), ToTime(DateTime_141399200(2026, 10, 20, 17, 59, 21)), Text_1413A0190("", 0), 0x14)
{
}
