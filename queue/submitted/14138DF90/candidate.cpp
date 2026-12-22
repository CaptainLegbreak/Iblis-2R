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
struct Text_14138DF90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_14138DF90() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_14138DF90(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_14138DF90(const Text_14138DF90& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_14138DF90()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    __forceinline Text_14138DF90& Append(const char* pText, unsigned long long nLength) { return *(Text_14138DF90*)sub_000000014005F130((String_140035890*)this, pText, nLength); }
    static String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
};

// The value that a setting starts with.
struct Value_14138DF90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_14138DF90() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_14138DF90(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Value_14138DF90(const Value_14138DF90& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Value_14138DF90()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};
struct ConfigVar_14138DF90;
struct Registry_14138DF90
{
    void sub_0000000141321270(const Text_14138DF90& tName, const Text_14138DF90& tDescription, Value_14138DF90 tDefault, int nFlags, ConfigVar_14138DF90* pVar);   // 0x0000000141321270
    void sub_0000000141320630(const Text_14138DF90& tName, const Text_14138DF90& tDescription, unsigned int nDefault, int nFlags, ConfigVar_14138DF90* pVar);   // 0x0000000141320630
    void sub_0000000141320DA0(const Text_14138DF90& tName, const Text_14138DF90& tDescription, double fDefault, int nFlags, ConfigVar_14138DF90* pVar);   // 0x0000000141320DA0
    void sub_0000000141321040(const Text_14138DF90& tName, const Text_14138DF90& tDescription, bool bDefault, int nFlags, ConfigVar_14138DF90* pVar);   // 0x0000000141321040
    void sub_000000014131FBD0(const Text_14138DF90& tName, const Text_14138DF90& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_14138DF90* pVar);   // 0x000000014131FBD0
    void sub_00000001413214B0(const Text_14138DF90& tName, const Text_14138DF90& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_14138DF90* pVar);   // 0x00000001413214B0
};
void* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs the others pass a pointer that it does not read
struct State_14138DF90;
// A setting that is looked up by name.
struct ConfigVar_14138DF90
{
    State_14138DF90* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_14138DF90(const Text_14138DF90& tName, Value_14138DF90 tDefault, const Text_14138DF90& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_14138DF90*)sub_000000014131BF80())->sub_0000000141321270(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_14138DF90(const Text_14138DF90& tName, const unsigned int& nDefault, const Text_14138DF90& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_14138DF90*)sub_000000014131BF80())->sub_0000000141320630(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_14138DF90(const Text_14138DF90& tName, const double& fDefault, const Text_14138DF90& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_14138DF90*)sub_000000014131BF80())->sub_0000000141320DA0(tName, tDescription, fDefault, nFlags, this);
    }
    __forceinline ConfigVar_14138DF90(const Text_14138DF90& tName, const bool& bDefault, const Text_14138DF90& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_14138DF90*)sub_000000014131BF80())->sub_0000000141321040(tName, tDescription, bDefault, nFlags, this);
    }
    __forceinline ConfigVar_14138DF90(const Text_14138DF90& tName, const unsigned long long& nDefault, const Text_14138DF90& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_14138DF90*)sub_000000014131BF80())->sub_000000014131FBD0(tName, tDescription, nDefault, nFlags, this);
    }
};

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct __declspec(novtable) Counts_14138DF90
{
    __forceinline Counts_14138DF90() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* GetDeleter();   // 0x0000000140087430
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long nUses;                    // 0x08
    long nWeaks;                   // 0x0C
};

struct Report_14138DF90
{
    void* aData[4];

    Report_14138DF90(const Text_14138DF90& tName);   // 0x000000014138D070
};
struct Reports_14138DF90
{
    ConfigVar_14138DF90 tName;             // 0x00
    Report_14138DF90 tFlush;               // 0x10

    __forceinline Reports_14138DF90(const StringView& tText) : tName(Text_14138DF90("Application.Name", 16), Value_14138DF90(tText.pData, tText.nSize), Text_14138DF90("", 0), 0x14), tFlush(Text_14138DF90("Flush", 5)) {}
};

struct Holder_14138DF90 : Counts_14138DF90
{
    union { Reports_14138DF90 tObject; };   // 0x10

    __forceinline Holder_14138DF90(const StringView& tName) : tObject(tName) {}
    ~Holder_14138DF90();
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400784A0
    void Destroy() override;   // 0x000000014138E1C0
    void DeleteThis() override;   // 0x0000000140087400
};
struct Shared_14138DF90
{
    Reports_14138DF90* pObject;          // 0x00
    Counts_14138DF90* pCounts;             // 0x08
};
// Makes the report settings with their shared counts.
// 0x000000014138DF90
Shared_14138DF90* sub_000000014138DF90(Shared_14138DF90* pOut, const StringView& tName)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Holder_14138DF90), 16);
    Holder_14138DF90* pHolder = pMemory ? new (pMemory) Holder_14138DF90(tName) : nullptr;
    auto* pObject = &pHolder->tObject;
    pOut->pCounts = pHolder;
    pOut->pObject = pObject;
    return pOut;
}
