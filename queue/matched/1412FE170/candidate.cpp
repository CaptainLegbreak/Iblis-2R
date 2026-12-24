// iblis: std:c++17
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

inline void* __cdecl operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
#include <initializer_list>

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1412FE170
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1412FE170() : pData(aBuffer), nSize(0), nCapacity(15), bNotOwned(1) { pData = aBuffer; pData[0] = 0; }
    __forceinline Text_1412FE170(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_1412FE170(const Text_1412FE170& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_1412FE170()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
    __forceinline Text_1412FE170& Append(const char* pText, unsigned long long nLength) { return *(Text_1412FE170*)sub_000000014005EEE0((String_1400357E0*)this, pText, nLength); }
    static String_1400357E0* sub_000000014005EEE0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};

// Text whose destructor is called, not inlined: the array's loop does that.
struct Part_1412FE170
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline Part_1412FE170(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Part_1412FE170(const Text_1412FE170& tText) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, tText.pData, tText.nSize); }
    ~Part_1412FE170();   // 0x000000014005CC00
    // iblis: differs the same destructor under this type's name
};
struct Array_1412D99E0;
struct Range_1412D99E0;
Array_1412D99E0* sub_00000001412D99E0(Array_1412D99E0* pThis, const Range_1412D99E0* pRange);   // 0x00000001412D99E0
struct TextArray_1412FE170
{
    void* aData[3];

    __forceinline TextArray_1412FE170(const std::initializer_list<Part_1412FE170>& tList) { sub_00000001412D99E0((Array_1412D99E0*)this, (const Range_1412D99E0*)&tList); }
    ~TextArray_1412FE170();   // 0x000000014005CC40
};
Text_1412FE170 sub_0000000141299480(const TextArray_1412FE170& tParts, Text_1412FE170 tSeparator);   // 0x0000000141299480

struct Time_1412FE170 { long long nTicks; };
// The value that a setting starts with.
struct Value_1412FE170
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_1412FE170() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000FLL) { pData = aBuffer; pData[0] = 0; }
    __forceinline Value_1412FE170(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Value_1412FE170(const Value_1412FE170& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Value_1412FE170()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};
struct ConfigVar_1412FE170;
struct Registry_1412FE170
{
    void sub_000000014129ACC0(const Text_1412FE170& tName, const Text_1412FE170& tDescription, Value_1412FE170 tDefault, int nFlags, ConfigVar_1412FE170* pVar);   // 0x000000014129ACC0
    void sub_000000014129A080(const Text_1412FE170& tName, const Text_1412FE170& tDescription, unsigned int nDefault, int nFlags, ConfigVar_1412FE170* pVar);   // 0x000000014129A080
    void sub_000000014129A7F0(const Text_1412FE170& tName, const Text_1412FE170& tDescription, double fDefault, int nFlags, ConfigVar_1412FE170* pVar);   // 0x000000014129A7F0
    void sub_000000014129AA90(const Text_1412FE170& tName, const Text_1412FE170& tDescription, bool bDefault, int nFlags, ConfigVar_1412FE170* pVar);   // 0x000000014129AA90
    void sub_0000000141299620(const Text_1412FE170& tName, const Text_1412FE170& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_1412FE170* pVar);   // 0x0000000141299620
    void sub_000000014129AF00(const Text_1412FE170& tName, const Text_1412FE170& tDescription, Time_1412FE170 nDefault, int nFlags, ConfigVar_1412FE170* pVar);   // 0x000000014129AF00
};
void* sub_00000001412959D0();   // 0x00000001412959D0
// iblis: differs the others pass a pointer that it does not read
struct State_1412FE170;
// A setting that is looked up by name.
struct ConfigVar_1412FE170
{
    State_1412FE170* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_1412FE170(const Text_1412FE170& tName, Value_1412FE170 tDefault, const Text_1412FE170& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1412FE170*)sub_00000001412959D0())->sub_000000014129ACC0(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_1412FE170(const Text_1412FE170& tName, const unsigned int& nDefault, const Text_1412FE170& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1412FE170*)sub_00000001412959D0())->sub_000000014129A080(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_1412FE170(const Text_1412FE170& tName, const double& fDefault, const Text_1412FE170& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1412FE170*)sub_00000001412959D0())->sub_000000014129A7F0(tName, tDescription, fDefault, nFlags, this);
    }
    __forceinline ConfigVar_1412FE170(const Text_1412FE170& tName, const bool& bDefault, const Text_1412FE170& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1412FE170*)sub_00000001412959D0())->sub_000000014129AA90(tName, tDescription, bDefault, nFlags, this);
    }
    __forceinline ConfigVar_1412FE170(const Text_1412FE170& tName, const unsigned long long& nDefault, const Text_1412FE170& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1412FE170*)sub_00000001412959D0())->sub_0000000141299620(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_1412FE170(const TextArray_1412FE170& tParts, Value_1412FE170 tDefault, const Text_1412FE170& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        Text_1412FE170 tName = sub_0000000141299480(tParts, Text_1412FE170(".", 1));
        ((Registry_1412FE170*)sub_00000001412959D0())->sub_000000014129ACC0(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_1412FE170(const TextArray_1412FE170& tParts, const Time_1412FE170& nDefault, const Text_1412FE170& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        Text_1412FE170 tName = sub_0000000141299480(tParts, Text_1412FE170(".", 1));
        ((Registry_1412FE170*)sub_00000001412959D0())->sub_000000014129AF00(tName, tDescription, nDefault, nFlags, this);
    }
};
// The settings that a report keeps between runs.
struct Report_1412FE170
{
    ConfigVar_1412FE170 tStatus;           // 0x00
    ConfigVar_1412FE170 tLastRun;          // 0x10

    Report_1412FE170(const Text_1412FE170& tName);
};
// Sets up a report's settings.
// 0x00000001412FE170
Report_1412FE170::Report_1412FE170(const Text_1412FE170& tName)
    : tStatus(TextArray_1412FE170({Part_1412FE170("Report", 6), Part_1412FE170(tName), Part_1412FE170("Status", 6)}), Value_1412FE170("", 0), Text_1412FE170("", 0), 0x14),
      tLastRun(TextArray_1412FE170({Part_1412FE170("Report", 6), Part_1412FE170(tName), Part_1412FE170("LastRun", 7)}), Time_1412FE170{0}, Text_1412FE170("", 0), 0x14)
{
}
