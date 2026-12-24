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
struct Text_1412D3AC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1412D3AC0() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_1412D3AC0(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_1412D3AC0(const Text_1412D3AC0& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_1412D3AC0()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
    __forceinline Text_1412D3AC0& Append(const char* pText, unsigned long long nLength) { return *(Text_1412D3AC0*)sub_000000014005EEE0((String_1400357E0*)this, pText, nLength); }
    __forceinline const StringView& Wrap(const StringView& tPrefix, const StringView& tSuffix) const { return *sub_00000001404785B0(this, &tPrefix, &tSuffix); }
    static const StringView* sub_00000001404785B0(const Text_1412D3AC0* pText, const StringView* pPrefix, const StringView* pSuffix);   // 0x00000001404785B0
    static String_1400357E0* sub_000000014005EEE0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};

// The value that a setting starts with.
struct Value_1412D3AC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_1412D3AC0() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_1412D3AC0(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Value_1412D3AC0(const Value_1412D3AC0& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Value_1412D3AC0()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};
struct ConfigVar_1412D3AC0;
struct Registry_1412D3AC0
{
    void sub_000000014129ACC0(const Text_1412D3AC0& tName, const Text_1412D3AC0& tDescription, Value_1412D3AC0 tDefault, int nFlags, ConfigVar_1412D3AC0* pVar);   // 0x000000014129ACC0
    void sub_000000014129A080(const Text_1412D3AC0& tName, const Text_1412D3AC0& tDescription, unsigned int nDefault, int nFlags, ConfigVar_1412D3AC0* pVar);   // 0x000000014129A080
    void sub_000000014129A7F0(const Text_1412D3AC0& tName, const Text_1412D3AC0& tDescription, double fDefault, int nFlags, ConfigVar_1412D3AC0* pVar);   // 0x000000014129A7F0
};
void* sub_00000001412959D0();   // 0x00000001412959D0
// iblis: differs the others pass a pointer that it does not read
struct State_1412D3AC0;
// A setting that is looked up by name.
struct ConfigVar_1412D3AC0
{
    State_1412D3AC0* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_1412D3AC0(const Text_1412D3AC0& tName, Value_1412D3AC0 tDefault, const Text_1412D3AC0& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1412D3AC0*)sub_00000001412959D0())->sub_000000014129ACC0(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_1412D3AC0(const Text_1412D3AC0& tName, const unsigned int& nDefault, const Text_1412D3AC0& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1412D3AC0*)sub_00000001412959D0())->sub_000000014129A080(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_1412D3AC0(const Text_1412D3AC0& tName, const double& fDefault, const Text_1412D3AC0& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1412D3AC0*)sub_00000001412959D0())->sub_000000014129A7F0(tName, tDescription, fDefault, nFlags, this);
    }
};

void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs most callers use this name; one names it as its own type's assignment
// Text that is assigned to.
struct Field_1412D3AC0
{
    void* aData[5];

    __forceinline Field_1412D3AC0& operator=(const StringView& tText) { sub_00000001400648B0(this, tText.pData, tText.nSize); return *this; }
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

struct __declspec(novtable) Counts_1412D3AC0
{
    __forceinline Counts_1412D3AC0() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* GetDeleter();   // 0x0000000140078600
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long nUses;                    // 0x08
    long nWeaks;                   // 0x0C
};

struct Map_140B89240;
struct String_140C2E2D0;
struct String_140B89240;
String_140B89240* sub_0000000140B89240(Map_140B89240* pMap, const String_140C2E2D0* pKey);   // 0x0000000140B89240
struct Names_1412D3AC0
{
    void* aData[4];

    __forceinline Field_1412D3AC0& operator[](const Text_1412D3AC0& tName) { return *(Field_1412D3AC0*)sub_0000000140B89240((Map_140B89240*)this, (const String_140C2E2D0*)&tName); }
};
struct State_1412D3AC0
{
    char aData[0xD8];
    Names_1412D3AC0 tNames;                // 0xD8
    Field_1412D3AC0 tGroup;                // 0xF8
};

struct Statistic_1412D3AC0
{
    ConfigVar_1412D3AC0 tVar;              // 0x00
    __forceinline Statistic_1412D3AC0(const Text_1412D3AC0& tName, const double& tDefault, const Text_1412D3AC0& tDescription, int nFlags) : tVar(tName, tDefault, tDescription, nFlags)
    {
        tVar.pState->tNames[Text_1412D3AC0("name", 4)] = Text_1412D3AC0(tName).Wrap(StringView{"Stats.", 6}, StringView{"", 0});
        tVar.pState->tGroup = StringView{"Stats.Generic", 13};
    }
};

struct Holder_1412D3AC0 : Counts_1412D3AC0
{
    union { Statistic_1412D3AC0 tObject; };   // 0x10

    __forceinline Holder_1412D3AC0(const Text_1412D3AC0& tName) : tObject(tName, 0.0, Text_1412D3AC0("", 0), 0x18) {}
    ~Holder_1412D3AC0();
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400784A0
    void Destroy() override;   // 0x00000001412D3D00
    void DeleteThis() override;   // 0x00000001400785D0
};
struct Shared_1412D3AC0
{
    Statistic_1412D3AC0* pObject;          // 0x00
    Counts_1412D3AC0* pCounts;             // 0x08
};
// Makes a statistic with its shared counts.
// 0x00000001412D3AC0
Shared_1412D3AC0* sub_00000001412D3AC0(Shared_1412D3AC0* pOut, const Text_1412D3AC0& tName)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Holder_1412D3AC0), 16);
    Holder_1412D3AC0* pHolder = pMemory ? new (pMemory) Holder_1412D3AC0(tName) : nullptr;
    Statistic_1412D3AC0* pStatistic = &pHolder->tObject;
    pOut->pObject = pStatistic;
    pOut->pCounts = pHolder;
    return pOut;
}
