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
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141390890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141390890() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_141390890(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_141390890(const Text_141390890& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_141390890()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    __forceinline Text_141390890& Append(const char* pText, unsigned long long nLength) { return *(Text_141390890*)sub_000000014005F130((String_140035890*)this, pText, nLength); }
    __forceinline const StringView& Wrap(const StringView& tPrefix, const StringView& tSuffix) const { return *sub_00000001404C4530(this, &tPrefix, &tSuffix); }
    static const StringView* sub_00000001404C4530(const Text_141390890* pText, const StringView* pPrefix, const StringView* pSuffix);   // 0x00000001404C4530
    static String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
};

// The value that a setting starts with.
struct Value_141390890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_141390890() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_141390890(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Value_141390890(const Value_141390890& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Value_141390890()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};
struct ConfigVar_141390890;
struct Registry_141390890
{
    void sub_0000000141321270(const Text_141390890& tName, const Text_141390890& tDescription, Value_141390890 tDefault, int nFlags, ConfigVar_141390890* pVar);   // 0x0000000141321270
    void sub_0000000141320630(const Text_141390890& tName, const Text_141390890& tDescription, unsigned int nDefault, int nFlags, ConfigVar_141390890* pVar);   // 0x0000000141320630
    void sub_0000000141320DA0(const Text_141390890& tName, const Text_141390890& tDescription, double fDefault, int nFlags, ConfigVar_141390890* pVar);   // 0x0000000141320DA0
};
void* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs the others pass a pointer that it does not read
struct State_141390890;
// A setting that is looked up by name.
struct ConfigVar_141390890
{
    State_141390890* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_141390890(const Text_141390890& tName, const Value_141390890& tDefault, const Text_141390890& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141390890*)sub_000000014131BF80())->sub_0000000141321270(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_141390890(const Text_141390890& tName, const unsigned int& nDefault, const Text_141390890& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141390890*)sub_000000014131BF80())->sub_0000000141320630(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_141390890(const Text_141390890& tName, const double& fDefault, const Text_141390890& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141390890*)sub_000000014131BF80())->sub_0000000141320DA0(tName, tDescription, fDefault, nFlags, this);
    }
};

void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs most callers use this name; one names it as its own type's assignment
// Text that is assigned to.
struct Field_141390890
{
    void* aData[5];

    __forceinline Field_141390890& operator=(const StringView& tText) { sub_0000000140069E00(this, tText.pData, tText.nSize); return *this; }
};

// An open hash table that starts empty.
struct Table_141390890
{
    unsigned long long nMinimum;            // 0x00
    void* pBuckets;                         // 0x08
    void* pEnd;                             // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Table_141390890() : nMinimum(8) { pBuckets = pEnd = nullptr; fMaxLoad = 1.0f; }
};

struct Map_140C03CC0;
struct String_140CA9E50;
struct String_140C03CC0;
String_140C03CC0* sub_0000000140C03CC0(Map_140C03CC0* pMap, const String_140CA9E50* pKey);   // 0x0000000140C03CC0
struct Names_141390890
{
    void* aData[4];

    __forceinline Field_141390890& operator[](const Text_141390890& tName) { return *(Field_141390890*)sub_0000000140C03CC0((Map_140C03CC0*)this, (const String_140CA9E50*)&tName); }
};
struct State_141390890
{
    char aData[0xD8];
    Names_141390890 tNames;                // 0xD8
    Field_141390890 tGroup;                // 0xF8
};

struct Statistic_141390890
{
    ConfigVar_141390890 tVar;              // 0x00
    __forceinline Statistic_141390890(const Text_141390890& tName, Value_141390890 tDefault, const Text_141390890& tDescription, int nFlags) : tVar(tName, tDefault, tDescription, nFlags)
    {
        tVar.pState->tNames[Text_141390890("name", 4)] = Text_141390890(tName).Wrap(StringView{"Stats.", 6}, StringView{"", 0});
        tVar.pState->tGroup = StringView{"Stats.Generic", 13};
    }
};

struct Browser_141390890
{
    virtual void Slot0();   // 0x00000001413911B0
    void* p08;                              // 0x08
    Statistic_141390890 tVersion;          // 0x10
    bool b20;                               // 0x20
    bool b21;                               // 0x21
    int n24;                                // 0x24
    Table_141390890 tFirst;                // 0x28
    Table_141390890 tSecond;               // 0x48
    Table_141390890 tThird;                // 0x68

    Browser_141390890(void* p);
};
// Sets up the mDNS browser and its version statistic.
// 0x0000000141390890
Browser_141390890::Browser_141390890(void* p) : p08(p), tVersion(Text_141390890("UPNP.mDNS.Version", 17), Value_141390890(), Text_141390890("", 0), 0x18), b20(false), b21(true), n24(0)
{
}
