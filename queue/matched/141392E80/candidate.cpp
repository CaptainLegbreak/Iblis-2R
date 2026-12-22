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
struct Text_141392E80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141392E80() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_141392E80(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_141392E80(const Text_141392E80& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_141392E80()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    __forceinline Text_141392E80& Append(const char* pText, unsigned long long nLength) { return *(Text_141392E80*)sub_000000014005F130((String_140035890*)this, pText, nLength); }
    static String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
};

// The value that a setting starts with.
struct Value_141392E80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_141392E80() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_141392E80(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Value_141392E80(const Value_141392E80& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Value_141392E80()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};
struct ConfigVar_141392E80;
struct Registry_141392E80
{
    void sub_0000000141321270(const Text_141392E80& tName, const Text_141392E80& tDescription, Value_141392E80 tDefault, int nFlags, ConfigVar_141392E80* pVar);   // 0x0000000141321270
    void sub_0000000141320630(const Text_141392E80& tName, const Text_141392E80& tDescription, unsigned int nDefault, int nFlags, ConfigVar_141392E80* pVar);   // 0x0000000141320630
    void sub_0000000141320DA0(const Text_141392E80& tName, const Text_141392E80& tDescription, double fDefault, int nFlags, ConfigVar_141392E80* pVar);   // 0x0000000141320DA0
};
void* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs the others pass a pointer that it does not read
struct State_141392E80;
// A setting that is looked up by name.
struct ConfigVar_141392E80
{
    State_141392E80* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_141392E80(const Text_141392E80& tName, Value_141392E80 tDefault, const Text_141392E80& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141392E80*)sub_000000014131BF80())->sub_0000000141321270(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_141392E80(const Text_141392E80& tName, const unsigned int& nDefault, const Text_141392E80& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141392E80*)sub_000000014131BF80())->sub_0000000141320630(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_141392E80(const Text_141392E80& tName, const double& fDefault, const Text_141392E80& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141392E80*)sub_000000014131BF80())->sub_0000000141320DA0(tName, tDescription, fDefault, nFlags, this);
    }
};

// An open hash table that starts empty.
struct Table_141392E80
{
    unsigned long long nMinimum;            // 0x00
    void* pBuckets;                         // 0x08
    void* pEnd;                             // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Table_141392E80() : nMinimum(8) { pBuckets = pEnd = nullptr; fMaxLoad = 1.0f; }
};

struct Entry_141392E80
{
    char aData[0x28];
};
struct Part_141392E80
{
    char aData[0x28];

    Part_141392E80();   // 0x0000000141392C80
};
struct Filter_141392E80
{
    virtual void Slot0();   // 0x000000014130BDD0
    void* pFirst;                           // 0x08
    Table_141392E80 tFirst;                // 0x10
    int nFirst;                             // 0x30
    Text_141392E80 tText;                  // 0x38
    Table_141392E80 tSecond;               // 0x60
    bool a80[2];                            // 0x80
    Table_141392E80 tThird;                // 0x88
    bool bA8;                               // 0xA8
    long long nLast;                        // 0xB0
    ConfigVar_141392E80 tFilter;           // 0xB8

    __forceinline Filter_141392E80() : pFirst(nullptr), nFirst(0), a80{false,false}, bA8(false), nLast(-1),
        tFilter(Text_141392E80("Client.Local.Rpc.Filter", 23), Value_141392E80("", 0), Text_141392E80("", 0), 0x11) {}
};
struct Client_141392E80
{
    virtual void Slot0();   // 0x0000000141393100
    const char* szName;                     // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    Part_141392E80 tPart;                  // 0x20
    Text_141392E80 tText;                  // 0x48
    Filter_141392E80 tFilter;              // 0x70
    Table_141392E80 tTable;                // 0x138

    Client_141392E80(void* pA, void* pB);
};
// Sets up the local client.
// 0x0000000141392E80
Client_141392E80::Client_141392E80(void* pA, void* pB) : szName("pnm"), p10(pA), p18(pB)
{
}
