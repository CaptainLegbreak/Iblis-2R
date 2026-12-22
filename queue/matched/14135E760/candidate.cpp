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
struct Text_14135E760
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_14135E760() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_14135E760(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_14135E760(const Text_14135E760& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_14135E760()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    __forceinline Text_14135E760& Append(const char* pText, unsigned long long nLength) { return *(Text_14135E760*)sub_000000014005F130((String_140035890*)this, pText, nLength); }
    __forceinline const StringView& Wrap(const StringView& tPrefix, const StringView& tSuffix) const { return *sub_00000001404C4530(this, &tPrefix, &tSuffix); }
    static const StringView* sub_00000001404C4530(const Text_14135E760* pText, const StringView* pPrefix, const StringView* pSuffix);   // 0x00000001404C4530
    static String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
};

// The value that a setting starts with.
struct Value_14135E760
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_14135E760() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_14135E760(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Value_14135E760(const Value_14135E760& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Value_14135E760()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};
struct ConfigVar_14135E760;
struct Registry_14135E760
{
    void sub_0000000141321270(const Text_14135E760& tName, const Text_14135E760& tDescription, Value_14135E760 tDefault, int nFlags, ConfigVar_14135E760* pVar);   // 0x0000000141321270
    void sub_0000000141320630(const Text_14135E760& tName, const Text_14135E760& tDescription, unsigned int nDefault, int nFlags, ConfigVar_14135E760* pVar);   // 0x0000000141320630
    void sub_0000000141320DA0(const Text_14135E760& tName, const Text_14135E760& tDescription, double fDefault, int nFlags, ConfigVar_14135E760* pVar);   // 0x0000000141320DA0
};
void* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs the others pass a pointer that it does not read
struct State_14135E760;
// A setting that is looked up by name.
struct ConfigVar_14135E760
{
    State_14135E760* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_14135E760(const Text_14135E760& tName, Value_14135E760 tDefault, const Text_14135E760& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_14135E760*)sub_000000014131BF80())->sub_0000000141321270(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_14135E760(const Text_14135E760& tName, const unsigned int& nDefault, const Text_14135E760& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_14135E760*)sub_000000014131BF80())->sub_0000000141320630(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_14135E760(const Text_14135E760& tName, const double& fDefault, const Text_14135E760& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_14135E760*)sub_000000014131BF80())->sub_0000000141320DA0(tName, tDescription, fDefault, nFlags, this);
    }
};

void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs most callers use this name; one names it as its own type's assignment
// Text that is assigned to.
struct Field_14135E760
{
    void* aData[5];

    __forceinline Field_14135E760& operator=(const StringView& tText) { sub_0000000140069E00(this, tText.pData, tText.nSize); return *this; }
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

struct __declspec(novtable) Counts_14135E760
{
    __forceinline Counts_14135E760() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* GetDeleter();   // 0x0000000140087430
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long nUses;                    // 0x08
    long nWeaks;                   // 0x0C
};

struct Map_140C03CC0;
struct String_140CA9E50;
struct String_140C03CC0;
String_140C03CC0* sub_0000000140C03CC0(Map_140C03CC0* pMap, const String_140CA9E50* pKey);   // 0x0000000140C03CC0
struct Names_14135E760
{
    void* aData[4];

    __forceinline Field_14135E760& operator[](const Text_14135E760& tName) { return *(Field_14135E760*)sub_0000000140C03CC0((Map_140C03CC0*)this, (const String_140CA9E50*)&tName); }
};
struct State_14135E760
{
    char aData[0xD8];
    Names_14135E760 tNames;                // 0xD8
    Field_14135E760 tGroup;                // 0xF8
};

struct Statistic_14135E760
{
    ConfigVar_14135E760 tVar;              // 0x00
    __forceinline Statistic_14135E760(const Text_14135E760& tName, const double& tDefault, const Text_14135E760& tDescription, int nFlags) : tVar(tName, tDefault, tDescription, nFlags)
    {
        tVar.pState->tNames[Text_14135E760("name", 4)] = Text_14135E760(tName).Wrap(StringView{"Stats.", 6}, StringView{"", 0});
        tVar.pState->tGroup = StringView{"Stats.Generic", 13};
    }
};

struct Holder_14135E760 : Counts_14135E760
{
    union { Statistic_14135E760 tObject; };   // 0x10

    __forceinline Holder_14135E760(const Text_14135E760& tName) : tObject(tName, 0.0, Text_14135E760("", 0), 0x18) {}
    ~Holder_14135E760();
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400784A0
    void Destroy() override;   // 0x000000014135E9A0
    void DeleteThis() override;   // 0x0000000140087400
};
struct Shared_14135E760
{
    Statistic_14135E760* pObject;          // 0x00
    Counts_14135E760* pCounts;             // 0x08
};
// Makes a statistic with its shared counts.
// 0x000000014135E760
Shared_14135E760* sub_000000014135E760(Shared_14135E760* pOut, const Text_14135E760& tName)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Holder_14135E760), 16);
    Holder_14135E760* pHolder = pMemory ? new (pMemory) Holder_14135E760(tName) : nullptr;
    Statistic_14135E760* pStatistic = &pHolder->tObject;
    pOut->pObject = pStatistic;
    pOut->pCounts = pHolder;
    return pOut;
}
