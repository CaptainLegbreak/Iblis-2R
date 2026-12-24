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
struct Text_1412FF090
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1412FF090() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_1412FF090(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_1412FF090(const Text_1412FF090& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_1412FF090()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
    __forceinline Text_1412FF090& Append(const char* pText, unsigned long long nLength) { return *(Text_1412FF090*)sub_000000014005EEE0((String_1400357E0*)this, pText, nLength); }
    static String_1400357E0* sub_000000014005EEE0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};

// The value that a setting starts with.
struct Value_1412FF090
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_1412FF090() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_1412FF090(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Value_1412FF090(const Value_1412FF090& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Value_1412FF090()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};
struct ConfigVar_1412FF090;
struct Registry_1412FF090
{
    void sub_000000014129ACC0(const Text_1412FF090& tName, const Text_1412FF090& tDescription, Value_1412FF090 tDefault, int nFlags, ConfigVar_1412FF090* pVar);   // 0x000000014129ACC0
    void sub_000000014129A080(const Text_1412FF090& tName, const Text_1412FF090& tDescription, unsigned int nDefault, int nFlags, ConfigVar_1412FF090* pVar);   // 0x000000014129A080
    void sub_000000014129A7F0(const Text_1412FF090& tName, const Text_1412FF090& tDescription, double fDefault, int nFlags, ConfigVar_1412FF090* pVar);   // 0x000000014129A7F0
    void sub_000000014129AA90(const Text_1412FF090& tName, const Text_1412FF090& tDescription, bool bDefault, int nFlags, ConfigVar_1412FF090* pVar);   // 0x000000014129AA90
    void sub_0000000141299620(const Text_1412FF090& tName, const Text_1412FF090& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_1412FF090* pVar);   // 0x0000000141299620
    void sub_000000014129AF00(const Text_1412FF090& tName, const Text_1412FF090& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_1412FF090* pVar);   // 0x000000014129AF00
};
void* sub_00000001412959D0();   // 0x00000001412959D0
// iblis: differs the others pass a pointer that it does not read
struct State_1412FF090;
// A setting that is looked up by name.
struct ConfigVar_1412FF090
{
    State_1412FF090* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_1412FF090(const Text_1412FF090& tName, Value_1412FF090 tDefault, const Text_1412FF090& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1412FF090*)sub_00000001412959D0())->sub_000000014129ACC0(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_1412FF090(const Text_1412FF090& tName, const unsigned int& nDefault, const Text_1412FF090& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1412FF090*)sub_00000001412959D0())->sub_000000014129A080(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_1412FF090(const Text_1412FF090& tName, const double& fDefault, const Text_1412FF090& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1412FF090*)sub_00000001412959D0())->sub_000000014129A7F0(tName, tDescription, fDefault, nFlags, this);
    }
    __forceinline ConfigVar_1412FF090(const Text_1412FF090& tName, const bool& bDefault, const Text_1412FF090& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1412FF090*)sub_00000001412959D0())->sub_000000014129AA90(tName, tDescription, bDefault, nFlags, this);
    }
    __forceinline ConfigVar_1412FF090(const Text_1412FF090& tName, const unsigned long long& nDefault, const Text_1412FF090& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1412FF090*)sub_00000001412959D0())->sub_0000000141299620(tName, tDescription, nDefault, nFlags, this);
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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct __declspec(novtable) Counts_1412FF090
{
    __forceinline Counts_1412FF090() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* GetDeleter();   // 0x0000000140078600
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long nUses;                    // 0x08
    long nWeaks;                   // 0x0C
};

struct Report_1412FF090
{
    void* aData[4];

    Report_1412FF090(const Text_1412FF090& tName);   // 0x00000001412FE170
};
struct Reports_1412FF090
{
    ConfigVar_1412FF090 tName;             // 0x00
    Report_1412FF090 tFlush;               // 0x10

    __forceinline Reports_1412FF090(const StringView& tText) : tName(Text_1412FF090("Application.Name", 16), Value_1412FF090(tText.pData, tText.nSize), Text_1412FF090("", 0), 0x14), tFlush(Text_1412FF090("Flush", 5)) {}
};

struct Holder_1412FF090 : Counts_1412FF090
{
    union { Reports_1412FF090 tObject; };   // 0x10

    __forceinline Holder_1412FF090(const StringView& tName) : tObject(tName) {}
    ~Holder_1412FF090();
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014006E660
    void Destroy() override;   // 0x00000001412FF2C0
    void DeleteThis() override;   // 0x00000001400785D0
};
struct Shared_1412FF090
{
    Reports_1412FF090* pObject;          // 0x00
    Counts_1412FF090* pCounts;             // 0x08
};
// Makes the report settings with their shared counts.
// 0x00000001412FF090
Shared_1412FF090* sub_00000001412FF090(Shared_1412FF090* pOut, const StringView& tName)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Holder_1412FF090), 16);
    Holder_1412FF090* pHolder = pMemory ? new (pMemory) Holder_1412FF090(tName) : nullptr;
    auto* pObject = &pHolder->tObject;
    pOut->pCounts = pHolder;
    pOut->pObject = pObject;
    return pOut;
}
