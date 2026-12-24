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
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141301990
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141301990() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_141301990(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141301990(const Text_141301990& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_141301990()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
    __forceinline Text_141301990& Append(const char* pText, unsigned long long nLength) { return *(Text_141301990*)sub_000000014005EEE0((String_1400357E0*)this, pText, nLength); }
    __forceinline const StringView& Wrap(const StringView& tPrefix, const StringView& tSuffix) const { return *sub_00000001404785B0(this, &tPrefix, &tSuffix); }
    static const StringView* sub_00000001404785B0(const Text_141301990* pText, const StringView* pPrefix, const StringView* pSuffix);   // 0x00000001404785B0
    static String_1400357E0* sub_000000014005EEE0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};

// The value that a setting starts with.
struct Value_141301990
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_141301990() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_141301990(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Value_141301990(const Value_141301990& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Value_141301990()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};
struct ConfigVar_141301990;
struct Registry_141301990
{
    void sub_000000014129ACC0(const Text_141301990& tName, const Text_141301990& tDescription, Value_141301990 tDefault, int nFlags, ConfigVar_141301990* pVar);   // 0x000000014129ACC0
    void sub_000000014129A080(const Text_141301990& tName, const Text_141301990& tDescription, unsigned int nDefault, int nFlags, ConfigVar_141301990* pVar);   // 0x000000014129A080
    void sub_000000014129A7F0(const Text_141301990& tName, const Text_141301990& tDescription, double fDefault, int nFlags, ConfigVar_141301990* pVar);   // 0x000000014129A7F0
};
void* sub_00000001412959D0();   // 0x00000001412959D0
// iblis: differs the others pass a pointer that it does not read
struct State_141301990;
// A setting that is looked up by name.
struct ConfigVar_141301990
{
    State_141301990* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_141301990(const Text_141301990& tName, const Value_141301990& tDefault, const Text_141301990& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141301990*)sub_00000001412959D0())->sub_000000014129ACC0(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_141301990(const Text_141301990& tName, const unsigned int& nDefault, const Text_141301990& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141301990*)sub_00000001412959D0())->sub_000000014129A080(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_141301990(const Text_141301990& tName, const double& fDefault, const Text_141301990& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141301990*)sub_00000001412959D0())->sub_000000014129A7F0(tName, tDescription, fDefault, nFlags, this);
    }
};

void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs most callers use this name; one names it as its own type's assignment
// Text that is assigned to.
struct Field_141301990
{
    void* aData[5];

    __forceinline Field_141301990& operator=(const StringView& tText) { sub_00000001400648B0(this, tText.pData, tText.nSize); return *this; }
};

// An open hash table that starts empty.
struct Table_141301990
{
    unsigned long long nMinimum;            // 0x00
    void* pBuckets;                         // 0x08
    void* pEnd;                             // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Table_141301990() : nMinimum(8) { pBuckets = pEnd = nullptr; fMaxLoad = 1.0f; }
};

struct Map_140B89240;
struct String_140C2E2D0;
struct String_140B89240;
String_140B89240* sub_0000000140B89240(Map_140B89240* pMap, const String_140C2E2D0* pKey);   // 0x0000000140B89240
struct Names_141301990
{
    void* aData[4];

    __forceinline Field_141301990& operator[](const Text_141301990& tName) { return *(Field_141301990*)sub_0000000140B89240((Map_140B89240*)this, (const String_140C2E2D0*)&tName); }
};
struct State_141301990
{
    char aData[0xD8];
    Names_141301990 tNames;                // 0xD8
    Field_141301990 tGroup;                // 0xF8
};

struct Statistic_141301990
{
    ConfigVar_141301990 tVar;              // 0x00
    __forceinline Statistic_141301990(const Text_141301990& tName, Value_141301990 tDefault, const Text_141301990& tDescription, int nFlags) : tVar(tName, tDefault, tDescription, nFlags)
    {
        tVar.pState->tNames[Text_141301990("name", 4)] = Text_141301990(tName).Wrap(StringView{"Stats.", 6}, StringView{"", 0});
        tVar.pState->tGroup = StringView{"Stats.Generic", 13};
    }
};

struct Browser_141301990
{
    virtual void Slot0();   // 0x00000001413022B0
    void* p08;                              // 0x08
    Statistic_141301990 tVersion;          // 0x10
    bool b20;                               // 0x20
    bool b21;                               // 0x21
    int n24;                                // 0x24
    Table_141301990 tFirst;                // 0x28
    Table_141301990 tSecond;               // 0x48
    Table_141301990 tThird;                // 0x68

    Browser_141301990(void* p);
};
// Sets up the mDNS browser and its version statistic.
// 0x0000000141301990
Browser_141301990::Browser_141301990(void* p) : p08(p), tVersion(Text_141301990("UPNP.mDNS.Version", 17), Value_141301990(), Text_141301990("", 0), 0x18), b20(false), b21(true), n24(0)
{
}
