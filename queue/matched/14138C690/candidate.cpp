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
struct Text_14138C690
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_14138C690() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_14138C690(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_14138C690(const Text_14138C690& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_14138C690()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    __forceinline Text_14138C690& Append(const char* pText, unsigned long long nLength) { return *(Text_14138C690*)sub_000000014005F130((String_140035890*)this, pText, nLength); }
    static String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
};

// The value that a setting starts with.
struct Value_14138C690
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_14138C690() { pData = aBuffer; nSize = 0; nCapacity = 0x800000000000000FLL; aBuffer[0] = 0; }
    __forceinline Value_14138C690(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Value_14138C690(const Value_14138C690& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Value_14138C690()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};
struct ConfigVar_14138C690;
struct Registry_14138C690
{
    void sub_0000000141321270(const Text_14138C690& tName, const Text_14138C690& tDescription, Value_14138C690 tDefault, int nFlags, ConfigVar_14138C690* pVar);   // 0x0000000141321270
    void sub_0000000141320630(const Text_14138C690& tName, const Text_14138C690& tDescription, unsigned int nDefault, int nFlags, ConfigVar_14138C690* pVar);   // 0x0000000141320630
    void sub_0000000141320DA0(const Text_14138C690& tName, const Text_14138C690& tDescription, double fDefault, int nFlags, ConfigVar_14138C690* pVar);   // 0x0000000141320DA0
};
void* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs the others pass a pointer that it does not read
struct State_14138C690;
// A setting that is looked up by name.
struct ConfigVar_14138C690
{
    State_14138C690* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_14138C690(const Text_14138C690& tName, Value_14138C690 tDefault, const Text_14138C690& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_14138C690*)sub_000000014131BF80())->sub_0000000141321270(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_14138C690(const Text_14138C690& tName, const unsigned int& nDefault, const Text_14138C690& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_14138C690*)sub_000000014131BF80())->sub_0000000141320630(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_14138C690(const Text_14138C690& tName, const double& fDefault, const Text_14138C690& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_14138C690*)sub_000000014131BF80())->sub_0000000141320DA0(tName, tDescription, fDefault, nFlags, this);
    }
};
// The length of a literal, nothing for an empty one.
template <int N> __forceinline unsigned long long Length_14138C690(const char (&szText)[N]) { return szText[0] ? N - 1 : 0; }
extern const char g_000000014178E9E8[21];   // 0x000000014178E9E8
struct Aurora_14138C690
{
    virtual void Slot0();   // 0x000000014138C940
    ConfigVar_14138C690 tDnsName;          // 0x08
    ConfigVar_14138C690 tRegion;           // 0x18
    unsigned char nState;                   // 0x28

    Aurora_14138C690();
};
// Sets up the settings of the Aurora connection.
// 0x000000014138C690
Aurora_14138C690::Aurora_14138C690()
    : tDnsName(Text_14138C690("Client.Aurora.DnsName", 21), Value_14138C690(g_000000014178E9E8, Length_14138C690(g_000000014178E9E8)), Text_14138C690("", 0), 0x11),
      tRegion(Text_14138C690("Client.Aurora.Region", 20), Value_14138C690("??", 2), Text_14138C690("", 0), 0x11), nState(0xF2)
{
}
