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
struct Text_1412A5100
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1412A5100() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_1412A5100(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_1412A5100(const Text_1412A5100& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_1412A5100()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
    __forceinline Text_1412A5100& Append(const char* pText, unsigned long long nLength) { return *(Text_1412A5100*)sub_000000014005EEE0((String_1400357E0*)this, pText, nLength); }
    static String_1400357E0* sub_000000014005EEE0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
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

struct __declspec(novtable) Counts_1412A5100
{
    __forceinline Counts_1412A5100() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* GetDeleter();   // 0x0000000140078600
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct String_0000000140B47220 : Text_1412A5100
{
    String_0000000140B47220(const char* szFormat, ...);   // 0x0000000140B47220
};
struct ConfigVar_1412A5100;
struct Registry_1412A5100
{
    void sub_0000000141299DE0(const Text_1412A5100& tName, const Text_1412A5100& tDescription, unsigned char nDefault, int nFlags, ConfigVar_1412A5100* pVar);   // 0x0000000141299DE0
};
void* sub_00000001412959D0();   // 0x00000001412959D0
// iblis: differs the others pass a pointer that it does not read
template <class T> __forceinline T Min_1412A5100(T a, T b) { return !(a < b) ? b : a; }
// A setting that is looked up by name.
struct ConfigVar_1412A5100
{
    void* pState;                           // 0x00
    void* pCounts;                          // 0x08

    __forceinline ConfigVar_1412A5100(const Text_1412A5100& tName, const unsigned char& nDefault, const Text_1412A5100& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1412A5100*)sub_00000001412959D0())->sub_0000000141299DE0(tName, tDescription, Min_1412A5100<unsigned char>(nDefault, 1), nFlags, this);
    }
};
struct Array_1412A5100
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Array_1412A5100() : pData(nullptr), nCount(0), nCapacity(0) {}
};
// Where log messages come from: its name and its level.
struct Source_1412A5100
{
    Text_1412A5100 tName;                  // 0x00
    ConfigVar_1412A5100 tLevel;            // 0x28
    Array_1412A5100 tA;                    // 0x38
    Array_1412A5100 tB;                    // 0x50

    __forceinline Source_1412A5100(const StringView& tText, int nLevel)
        : tName(tText.pData, tText.nSize), tLevel(String_0000000140B47220("Log.Source.%s", tText.pData), (unsigned char)nLevel, Text_1412A5100("", 0), 1)
    {
    }
};
struct Holder_1412A5100 : Counts_1412A5100
{
    union { Source_1412A5100 tObject; };   // 0x10

    __forceinline Holder_1412A5100(const StringView& tText, const int& nLevel) : tObject(tText, nLevel) {}
    ~Holder_1412A5100();
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400784A0
    void Destroy() override;   // 0x00000001412A52E0
    void DeleteThis() override;   // 0x00000001400785D0
};
struct Shared_1412A5100
{
    Source_1412A5100* pObject;             // 0x00
    Counts_1412A5100* pCounts;             // 0x08
};
// Makes a log source with its shared counts.
// 0x00000001412A5100
Shared_1412A5100* sub_00000001412A5100(Shared_1412A5100* pOut, const StringView& tName, const int& nLevel)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Holder_1412A5100), 16);
    Holder_1412A5100* pHolder = pMemory ? new (pMemory) Holder_1412A5100(tName, nLevel) : nullptr;
    Source_1412A5100* pSource = &pHolder->tObject;
    pOut->pCounts = pHolder;
    pOut->pObject = pSource;
    return pOut;
}




