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
struct Text_141303FE0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141303FE0() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_141303FE0(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141303FE0(const Text_141303FE0& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_141303FE0()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
    __forceinline Text_141303FE0& Append(const char* pText, unsigned long long nLength) { return *(Text_141303FE0*)append((String_1400357E0*)this, pText, nLength); }
    static String_1400357E0* append(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};

// The value that a setting starts with.
struct Value_141303FE0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_141303FE0() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_141303FE0(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Value_141303FE0(const Value_141303FE0& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Value_141303FE0()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};
struct ConfigVar_141303FE0;
struct Registry_141303FE0
{
    void sub_000000014129ACC0(const Text_141303FE0& tName, const Text_141303FE0& tDescription, Value_141303FE0 tDefault, int nFlags, ConfigVar_141303FE0* pVar);   // 0x000000014129ACC0
    void sub_000000014129A080(const Text_141303FE0& tName, const Text_141303FE0& tDescription, unsigned int nDefault, int nFlags, ConfigVar_141303FE0* pVar);   // 0x000000014129A080
    void sub_000000014129A7F0(const Text_141303FE0& tName, const Text_141303FE0& tDescription, double fDefault, int nFlags, ConfigVar_141303FE0* pVar);   // 0x000000014129A7F0
};
void* sub_00000001412959D0();   // 0x00000001412959D0
// iblis: differs the others pass a pointer that it does not read
struct State_141303FE0;
// A setting that is looked up by name.
struct ConfigVar_141303FE0
{
    State_141303FE0* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_141303FE0(const Text_141303FE0& tName, Value_141303FE0 tDefault, const Text_141303FE0& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141303FE0*)sub_00000001412959D0())->sub_000000014129ACC0(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_141303FE0(const Text_141303FE0& tName, const unsigned int& nDefault, const Text_141303FE0& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141303FE0*)sub_00000001412959D0())->sub_000000014129A080(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_141303FE0(const Text_141303FE0& tName, const double& fDefault, const Text_141303FE0& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141303FE0*)sub_00000001412959D0())->sub_000000014129A7F0(tName, tDescription, fDefault, nFlags, this);
    }
};

// An open hash table that starts empty.
struct Table_141303FE0
{
    unsigned long long nMinimum;            // 0x00
    void* pBuckets;                         // 0x08
    void* pEnd;                             // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Table_141303FE0() : nMinimum(8) { pBuckets = pEnd = nullptr; fMaxLoad = 1.0f; }
};

struct Entry_141303FE0
{
    char aData[0x28];
};
// The same table with a flag of its own behind it.
struct FlaggedTable_141303FE0
{
    Table_141303FE0 tTable;       // 0x00
    bool b20;                               // 0x20

    __forceinline FlaggedTable_141303FE0() : b20(false) {}
};
struct Part_141303FE0
{
    char aData[0x28];

    Part_141303FE0();   // 0x0000000141303DE0
};
struct Filter_141303FE0
{
    virtual void Slot0();   // 0x0000000141286910
    void* pFirst;                           // 0x08
    FlaggedTable_141303FE0 tFirst;         // 0x10
    int nFirst;                             // 0x38
    Text_141303FE0 tText;                  // 0x40
    Table_141303FE0 tSecond;               // 0x68
    bool a88[2];                            // 0x88
    Table_141303FE0 tThird;                // 0x90
    bool bB0;                               // 0xB0
    long long nLast;                        // 0xB8
    ConfigVar_141303FE0 tFilter;           // 0xC0

    __forceinline Filter_141303FE0() : pFirst(nullptr), nFirst(0), a88{false,false}, bB0(false), nLast(-1),
        tFilter(Text_141303FE0("Client.Local.Rpc.Filter", 23), Value_141303FE0("", 0), Text_141303FE0("", 0), 0x11) {}
};
struct Client_141303FE0
{
    virtual void Slot0();   // 0x0000000141304270
    const char* szName;                     // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    Part_141303FE0 tPart;                  // 0x20
    Text_141303FE0 tText;                  // 0x48
    Filter_141303FE0 tFilter;              // 0x70
    Table_141303FE0 tTable;                // 0x140

    Client_141303FE0(void* pA, void* pB);
};
// Sets up the local client.
// 0x0000000141303FE0
Client_141303FE0::Client_141303FE0(void* pA, void* pB) : szName("pnm"), p10(pA), p18(pB)
{
}
