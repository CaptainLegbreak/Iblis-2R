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
struct Text_1412FDAF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1412FDAF0() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_1412FDAF0(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_1412FDAF0(const Text_1412FDAF0& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_1412FDAF0()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
    __forceinline Text_1412FDAF0& Append(const char* pText, unsigned long long nLength) { return *(Text_1412FDAF0*)sub_000000014005EEE0((String_1400357E0*)this, pText, nLength); }
    static String_1400357E0* sub_000000014005EEE0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};

// The value that a setting starts with.
struct Value_1412FDAF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_1412FDAF0() { pData = aBuffer; nSize = 0; nCapacity = 0x800000000000000FLL; aBuffer[0] = 0; }
    __forceinline Value_1412FDAF0(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Value_1412FDAF0(const Value_1412FDAF0& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Value_1412FDAF0()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};
struct ConfigVar_1412FDAF0;
struct Registry_1412FDAF0
{
    void sub_000000014129ACC0(const Text_1412FDAF0& tName, const Text_1412FDAF0& tDescription, Value_1412FDAF0 tDefault, int nFlags, ConfigVar_1412FDAF0* pVar);   // 0x000000014129ACC0
    void sub_000000014129A080(const Text_1412FDAF0& tName, const Text_1412FDAF0& tDescription, unsigned int nDefault, int nFlags, ConfigVar_1412FDAF0* pVar);   // 0x000000014129A080
    void sub_000000014129A7F0(const Text_1412FDAF0& tName, const Text_1412FDAF0& tDescription, double fDefault, int nFlags, ConfigVar_1412FDAF0* pVar);   // 0x000000014129A7F0
};
void* sub_00000001412959D0();   // 0x00000001412959D0
// iblis: differs the others pass a pointer that it does not read
struct State_1412FDAF0;
// A setting that is looked up by name.
struct ConfigVar_1412FDAF0
{
    State_1412FDAF0* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_1412FDAF0(const Text_1412FDAF0& tName, Value_1412FDAF0 tDefault, const Text_1412FDAF0& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1412FDAF0*)sub_00000001412959D0())->sub_000000014129ACC0(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_1412FDAF0(const Text_1412FDAF0& tName, const unsigned int& nDefault, const Text_1412FDAF0& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1412FDAF0*)sub_00000001412959D0())->sub_000000014129A080(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_1412FDAF0(const Text_1412FDAF0& tName, const double& fDefault, const Text_1412FDAF0& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1412FDAF0*)sub_00000001412959D0())->sub_000000014129A7F0(tName, tDescription, fDefault, nFlags, this);
    }
};
// The length of a literal, nothing for an empty one.
template <int N> __forceinline unsigned long long Length_1412FDAF0(const char (&szText)[N]) { return szText[0] ? N - 1 : 0; }
extern const char g_00000001416A1520[21];   // 0x00000001416A1520
struct Aurora_1412FDAF0
{
    virtual void Slot0();   // 0x000000014138C940
    ConfigVar_1412FDAF0 tDnsName;          // 0x08
    ConfigVar_1412FDAF0 tRegion;           // 0x18
    unsigned char nState;                   // 0x28

    Aurora_1412FDAF0();
};
// Sets up the settings of the Aurora connection.
// 0x00000001412FDAF0
Aurora_1412FDAF0::Aurora_1412FDAF0()
    : tDnsName(Text_1412FDAF0("Client.Aurora.DnsName", 21), Value_1412FDAF0(g_00000001416A1520, Length_1412FDAF0(g_00000001416A1520)), Text_1412FDAF0("", 0), 0x11),
      tRegion(Text_1412FDAF0("Client.Aurora.Region", 20), Value_1412FDAF0("??", 2), Text_1412FDAF0("", 0), 0x11), nState(0xF2)
{
}
