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
struct Text_14132B6B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_14132B6B0() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_14132B6B0(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_14132B6B0(const Text_14132B6B0& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_14132B6B0()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    __forceinline Text_14132B6B0& Append(const char* pText, unsigned long long nLength) { return *(Text_14132B6B0*)sub_000000014005F130((String_140035890*)this, pText, nLength); }
    static String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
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

struct __declspec(novtable) Counts_14132B6B0
{
    __forceinline Counts_14132B6B0() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* GetDeleter();   // 0x0000000140087430
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct String_0000000140BC1560 : Text_14132B6B0
{
    String_0000000140BC1560(const char* szFormat, ...);   // 0x0000000140BC1560
};
struct ConfigVar_14132B6B0;
struct Registry_14132B6B0
{
    void sub_0000000141320390(const Text_14132B6B0& tName, const Text_14132B6B0& tDescription, unsigned char nDefault, int nFlags, ConfigVar_14132B6B0* pVar);   // 0x0000000141320390
};
void* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs the others pass a pointer that it does not read
template <class T> __forceinline T Min_14132B6B0(T a, T b) { return !(a < b) ? b : a; }
// A setting that is looked up by name.
struct ConfigVar_14132B6B0
{
    void* pState;                           // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_14132B6B0(const Text_14132B6B0& tName, const unsigned char& nDefault, const Text_14132B6B0& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_14132B6B0*)sub_000000014131BF80())->sub_0000000141320390(tName, tDescription, Min_14132B6B0<unsigned char>(nDefault, 1), nFlags, this);
    }
};
struct Array_14132B6B0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Array_14132B6B0() : pData(nullptr), nCount(0), nCapacity(0) {}
};
// Where log messages come from: its name and its level.
struct Source_14132B6B0
{
    Text_14132B6B0 tName;                  // 0x00
    ConfigVar_14132B6B0 tLevel;            // 0x28
    Array_14132B6B0 tA;                    // 0x38
    Array_14132B6B0 tB;                    // 0x50

    __forceinline Source_14132B6B0(const StringView& tText, int nLevel)
        : tName(tText.pData, tText.nSize), tLevel(String_0000000140BC1560("Log.Source.%s", tText.pData), (unsigned char)nLevel, Text_14132B6B0("", 0), 1)
    {
    }
};
struct Holder_14132B6B0 : Counts_14132B6B0
{
    union { Source_14132B6B0 tObject; };   // 0x10

    __forceinline Holder_14132B6B0(const StringView& tText, const int& nLevel) : tObject(tText, nLevel) {}
    ~Holder_14132B6B0();
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400784A0
    void Destroy() override;   // 0x000000014132B890
    void DeleteThis() override;   // 0x0000000140087400
};
struct Shared_14132B6B0
{
    Source_14132B6B0* pObject;             // 0x00
    Counts_14132B6B0* pCounts;             // 0x08
};
// Makes a log source with its shared counts.
// 0x000000014132B6B0
Shared_14132B6B0* sub_000000014132B6B0(Shared_14132B6B0* pOut, const StringView& tName, const int& nLevel)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Holder_14132B6B0), 16);
    Holder_14132B6B0* pHolder = pMemory ? new (pMemory) Holder_14132B6B0(tName, nLevel) : nullptr;
    Source_14132B6B0* pSource = &pHolder->tObject;
    pOut->pCounts = pHolder;
    pOut->pObject = pSource;
    return pOut;
}




