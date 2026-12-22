// iblis: std:c++17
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

inline void* __cdecl operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
#include <initializer_list>

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_14138D070
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_14138D070() : pData(aBuffer), nSize(0), nCapacity(15), bNotOwned(1) { pData = aBuffer; pData[0] = 0; }
    __forceinline Text_14138D070(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_14138D070(const Text_14138D070& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_14138D070()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    __forceinline Text_14138D070& Append(const char* pText, unsigned long long nLength) { return *(Text_14138D070*)sub_000000014005F130((String_140035890*)this, pText, nLength); }
    static String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
};

// Text whose destructor is called, not inlined: the array's loop does that.
struct Part_14138D070
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline Part_14138D070(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Part_14138D070(const Text_14138D070& tText) { String_140035890::sub_000000014005CDA0((String_140035890*)this, tText.pData, tText.nSize); }
    ~Part_14138D070();   // 0x000000014005CBF0
    // iblis: differs the same destructor under this type's name
};
struct Array_141368600;
struct Range_141368600;
Array_141368600* sub_0000000141368600(Array_141368600* pThis, const Range_141368600* pRange);   // 0x0000000141368600
struct TextArray_14138D070
{
    void* aData[3];

    __forceinline TextArray_14138D070(const std::initializer_list<Part_14138D070>& tList) { sub_0000000141368600((Array_141368600*)this, (const Range_141368600*)&tList); }
    ~TextArray_14138D070();   // 0x000000014005CC30
};
Text_14138D070 sub_000000014131FA30(const TextArray_14138D070& tParts, Text_14138D070 tSeparator);   // 0x000000014131FA30

struct Time_14138D070 { long long nTicks; };
// The value that a setting starts with.
struct Value_14138D070
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_14138D070() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000FLL) { pData = aBuffer; pData[0] = 0; }
    __forceinline Value_14138D070(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Value_14138D070(const Value_14138D070& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Value_14138D070()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};
struct ConfigVar_14138D070;
struct Registry_14138D070
{
    void sub_0000000141321270(const Text_14138D070& tName, const Text_14138D070& tDescription, Value_14138D070 tDefault, int nFlags, ConfigVar_14138D070* pVar);   // 0x0000000141321270
    void sub_0000000141320630(const Text_14138D070& tName, const Text_14138D070& tDescription, unsigned int nDefault, int nFlags, ConfigVar_14138D070* pVar);   // 0x0000000141320630
    void sub_0000000141320DA0(const Text_14138D070& tName, const Text_14138D070& tDescription, double fDefault, int nFlags, ConfigVar_14138D070* pVar);   // 0x0000000141320DA0
    void sub_0000000141321040(const Text_14138D070& tName, const Text_14138D070& tDescription, bool bDefault, int nFlags, ConfigVar_14138D070* pVar);   // 0x0000000141321040
    void sub_000000014131FBD0(const Text_14138D070& tName, const Text_14138D070& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_14138D070* pVar);   // 0x000000014131FBD0
    void sub_00000001413214B0(const Text_14138D070& tName, const Text_14138D070& tDescription, Time_14138D070 nDefault, int nFlags, ConfigVar_14138D070* pVar);   // 0x00000001413214B0
};
void* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs the others pass a pointer that it does not read
struct State_14138D070;
// A setting that is looked up by name.
struct ConfigVar_14138D070
{
    State_14138D070* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_14138D070(const Text_14138D070& tName, Value_14138D070 tDefault, const Text_14138D070& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_14138D070*)sub_000000014131BF80())->sub_0000000141321270(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_14138D070(const Text_14138D070& tName, const unsigned int& nDefault, const Text_14138D070& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_14138D070*)sub_000000014131BF80())->sub_0000000141320630(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_14138D070(const Text_14138D070& tName, const double& fDefault, const Text_14138D070& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_14138D070*)sub_000000014131BF80())->sub_0000000141320DA0(tName, tDescription, fDefault, nFlags, this);
    }
    __forceinline ConfigVar_14138D070(const Text_14138D070& tName, const bool& bDefault, const Text_14138D070& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_14138D070*)sub_000000014131BF80())->sub_0000000141321040(tName, tDescription, bDefault, nFlags, this);
    }
    __forceinline ConfigVar_14138D070(const Text_14138D070& tName, const unsigned long long& nDefault, const Text_14138D070& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_14138D070*)sub_000000014131BF80())->sub_000000014131FBD0(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_14138D070(const TextArray_14138D070& tParts, Value_14138D070 tDefault, const Text_14138D070& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        Text_14138D070 tName = sub_000000014131FA30(tParts, Text_14138D070(".", 1));
        ((Registry_14138D070*)sub_000000014131BF80())->sub_0000000141321270(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_14138D070(const TextArray_14138D070& tParts, const Time_14138D070& nDefault, const Text_14138D070& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        Text_14138D070 tName = sub_000000014131FA30(tParts, Text_14138D070(".", 1));
        ((Registry_14138D070*)sub_000000014131BF80())->sub_00000001413214B0(tName, tDescription, nDefault, nFlags, this);
    }
};
// The settings that a report keeps between runs.
struct Report_14138D070
{
    ConfigVar_14138D070 tStatus;           // 0x00
    ConfigVar_14138D070 tLastRun;          // 0x10

    Report_14138D070(const Text_14138D070& tName);
};
// Sets up a report's settings.
// 0x000000014138D070
Report_14138D070::Report_14138D070(const Text_14138D070& tName)
    : tStatus(TextArray_14138D070({Part_14138D070("Report", 6), Part_14138D070(tName), Part_14138D070("Status", 6)}), Value_14138D070("", 0), Text_14138D070("", 0), 0x14),
      tLastRun(TextArray_14138D070({Part_14138D070("Report", 6), Part_14138D070(tName), Part_14138D070("LastRun", 7)}), Time_14138D070{0}, Text_14138D070("", 0), 0x14)
{
}
