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
struct Text_141352AB0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141352AB0() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_141352AB0(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_141352AB0(const Text_141352AB0& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_141352AB0()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    __forceinline Text_141352AB0& Append(const char* pText, unsigned long long nLength) { return *(Text_141352AB0*)sub_000000014005F130((String_140035890*)this, pText, nLength); }
    static String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
};

// The value that a setting starts with.
struct Value_141352AB0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_141352AB0() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_141352AB0(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Value_141352AB0(const Value_141352AB0& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Value_141352AB0()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};
struct ConfigVar_141352AB0;
struct Registry_141352AB0
{
    void sub_0000000141321270(const Text_141352AB0& tName, const Text_141352AB0& tDescription, Value_141352AB0 tDefault, int nFlags, ConfigVar_141352AB0* pVar);   // 0x0000000141321270
    void sub_0000000141320630(const Text_141352AB0& tName, const Text_141352AB0& tDescription, unsigned int nDefault, int nFlags, ConfigVar_141352AB0* pVar);   // 0x0000000141320630
    void sub_0000000141320DA0(const Text_141352AB0& tName, const Text_141352AB0& tDescription, double fDefault, int nFlags, ConfigVar_141352AB0* pVar);   // 0x0000000141320DA0
    void sub_0000000141321040(const Text_141352AB0& tName, const Text_141352AB0& tDescription, bool bDefault, int nFlags, ConfigVar_141352AB0* pVar);   // 0x0000000141321040
    void sub_000000014131FBD0(const Text_141352AB0& tName, const Text_141352AB0& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_141352AB0* pVar);   // 0x000000014131FBD0
    void sub_00000001413214B0(const Text_141352AB0& tName, const Text_141352AB0& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_141352AB0* pVar);   // 0x00000001413214B0
};
void* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs the others pass a pointer that it does not read
struct State_141352AB0;
// A setting that is looked up by name.
struct ConfigVar_141352AB0
{
    State_141352AB0* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_141352AB0(const Text_141352AB0& tName, Value_141352AB0 tDefault, const Text_141352AB0& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141352AB0*)sub_000000014131BF80())->sub_0000000141321270(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_141352AB0(const Text_141352AB0& tName, const unsigned int& nDefault, const Text_141352AB0& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141352AB0*)sub_000000014131BF80())->sub_0000000141320630(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_141352AB0(const Text_141352AB0& tName, const double& fDefault, const Text_141352AB0& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141352AB0*)sub_000000014131BF80())->sub_0000000141320DA0(tName, tDescription, fDefault, nFlags, this);
    }
    __forceinline ConfigVar_141352AB0(const Text_141352AB0& tName, const bool& bDefault, const Text_141352AB0& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141352AB0*)sub_000000014131BF80())->sub_0000000141321040(tName, tDescription, bDefault, nFlags, this);
    }
    __forceinline ConfigVar_141352AB0(const Text_141352AB0& tName, const unsigned long long& nDefault, const Text_141352AB0& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141352AB0*)sub_000000014131BF80())->sub_000000014131FBD0(tName, tDescription, nDefault, nFlags, this);
    }
};

// An open hash table that starts empty.
struct Table_141352AB0
{
    unsigned long long nMinimum;            // 0x00
    void* pBuckets;                         // 0x08
    void* pEnd;                             // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Table_141352AB0() : nMinimum(8) { pBuckets = pEnd = nullptr; fMaxLoad = 1.0f; }
};

struct Rpc_141352AB0
{
    virtual void Slot0();   // 0x0000000141356FD0
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    bool b20;                               // 0x20
    unsigned int nHash;                     // 0x24
    ConfigVar_141352AB0 tUseCheckValue;    // 0x28
    ConfigVar_141352AB0 tStrict;           // 0x38
    int n48;                                // 0x48
    Table_141352AB0 t50;                   // 0x50
    Table_141352AB0 t70;                   // 0x70
    Table_141352AB0 t90;                   // 0x90
    Table_141352AB0 tB0;                   // 0xB0
    Table_141352AB0 tD0;                   // 0xD0
    Table_141352AB0 tF0;                   // 0xF0
    Table_141352AB0 t110;                   // 0x110

    Rpc_141352AB0(void* pA, void* pB, void* pC);
};
// Sets up an RPC connection over a web socket.
// 0x0000000141352AB0
Rpc_141352AB0::Rpc_141352AB0(void* pA, void* pB, void* pC)
    : p08(pA), p10(pB), p18(pC), b20(false), nHash(0x968224F1), tUseCheckValue(Text_141352AB0("Rpc.WebSocket.UseCheckValue", 27), true, Text_141352AB0("", 0), 0x11),
      tStrict(Text_141352AB0("Rpc.WebSocket.RateLimitStrict", 29), false, Text_141352AB0("", 0), 0x11), n48(0)
{
}
