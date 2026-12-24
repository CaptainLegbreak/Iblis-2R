// iblis: std:c++17
#include <atomic>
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

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141311330() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141311330(const Text_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_141311330()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};

// The value that a setting starts with.
struct Value_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_141311330() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Value_141311330(const Value_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Value_141311330()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};
struct ConfigVar_141311330;
struct Registry_141311330
{
    void sub_000000014129ACC0(const Text_141311330& tName, const Text_141311330& tDescription, Value_141311330 tDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129ACC0
    void sub_000000014129A080(const Text_141311330& tName, const Text_141311330& tDescription, unsigned int nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129A080
    void sub_000000014129A7F0(const Text_141311330& tName, const Text_141311330& tDescription, double fDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129A7F0
    void sub_000000014129AA90(const Text_141311330& tName, const Text_141311330& tDescription, bool bDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129AA90
    void sub_0000000141299620(const Text_141311330& tName, const Text_141311330& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x0000000141299620
    void sub_000000014129AF00(const Text_141311330& tName, const Text_141311330& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129AF00
};
void* sub_00000001412959D0();   // 0x00000001412959D0
// iblis: differs the others pass a pointer that it does not read
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
template <class T>
struct Atomic
{
    T volatile tValue;
    __forceinline operator T() const { return tValue; }
};
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

// A setting's value, shared by all that look at it.
struct State_141311330
{
    char aUnk00[0xA8];
    unsigned int nFlags;                    // 0xA8
    char aUnkAC[0x179 - 0xAC];
    bool bValue;                            // 0x179
    char aUnk17A[0x1A0 - 0x17A];
    StringView tText;                       // 0x1A0
};
// A setting that is looked up by name.
struct ConfigVar_141311330
{
    State_141311330* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline const State_141311330* Get() const
    {
        if (pState && (bool)((pState->nFlags >> 4) & 1) && (*(Atomic<long long>*)&g_0000000141DCE268))
            GetCurrentThreadId();
        return pState;
    }

    __forceinline ConfigVar_141311330(const Text_141311330& tName, Value_141311330 tDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129ACC0(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const unsigned int& nDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129A080(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const double& fDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129A7F0(tName, tDescription, fDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const bool& bDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129AA90(tName, tDescription, bDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const unsigned long long& nDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_0000000141299620(tName, tDescription, nDefault, nFlags, this);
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


Value_141311330 sub_00000001412E9F30();   // 0x00000001412E9F30
// iblis: differs its definition writes the returned string through the hidden result pointer

extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
extern const char g_0000000141645AF8_Second[];   // 0x0000000141645AF8
extern const char g_000000014170ABE8[];   // 0x000000014170ABE8
extern const char g_000000014170C1F8[];   // 0x000000014170C1F8
extern const char g_000000014170C200[];   // 0x000000014170C200
extern const char g_0000000141715AF8[];   // 0x0000000141715AF8

struct Logger;
struct LoggerRegistry
{
    virtual void Add(Logger* pLogger);
    virtual void Remove(Logger* pLogger);
};

// Stand in for the compiler's vtable stores: a derived vtable is in place before the class's own members are constructed.
struct Object
{
    const void* pVtbl;                      // 0x00

    __forceinline Object() : pVtbl(g_0000000141645A60) {}
};

// Takes log messages; it is listed in a registry under its name for as long as it lives.
struct Logger
{
    const void* pVtbl;                      // 0x00
    LoggerRegistry* pRegistry;              // 0x08
    Text_141311330 tName;                   // 0x10

    __forceinline void Listen() { pRegistry->Add(this); }
    __forceinline Logger(LoggerRegistry* pRegistryIn, const Text_141311330& tNameIn) : pVtbl(g_000000014170ABE8), pRegistry(pRegistryIn), tName(tNameIn) {}
};

// Writes log messages to the console.
struct ConsoleLoggerBase : Logger
{
    __forceinline ConsoleLoggerBase(LoggerRegistry* pRegistryIn) : Logger(pRegistryIn, Text_141311330("Console", 7)) { pVtbl = g_0000000141715AF8; }
};
struct ConsoleLogger : ConsoleLoggerBase
{
    ConfigVar_141311330 tDisplayLines;      // 0x38

    __forceinline ConsoleLogger(LoggerRegistry* pRegistryIn)
        : ConsoleLoggerBase(pRegistryIn), tDisplayLines(Text_141311330("ConsoleLogger.DisplayLines", 26), true, Text_141311330("Display code line in Console output", 35), 0x11)
    {
        Listen();
    }
};

// Writes log messages to a file.
struct FileLogger
{
    char aUnk00[0x140];

    FileLogger(LoggerRegistry* pRegistry, const Value_141311330* pHost, const StringView* pFile);   // 0x000000014130C5A0
};

struct CountsVirtual
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
};

// Counts the owners of a shared object.
struct Counts
{
    const void* pVtbl;                      // 0x00
    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C

    __forceinline Counts() : nUses(1), nWeaks(1) {}
    __forceinline void Release()
    {
        if (nUses.fetch_add(-1) == 1)
        {
            ((CountsVirtual*)this)->Destroy();
            if (nWeaks.fetch_add(-1) + -1 == 0)
                ((CountsVirtual*)this)->DeleteThis();
        }
    }
};
// Stand in for the compiler's vtable stores.
struct ConsoleCounts : Counts
{
    __forceinline ConsoleCounts() { pVtbl = g_0000000141645AF8; }
};
struct FileCounts : Counts
{
    __forceinline FileCounts() { pVtbl = g_0000000141645AF8_Second; }
};
struct ConsoleHolder : ConsoleCounts
{
    union { ConsoleLogger tObject; };       // 0x10

    __forceinline ConsoleHolder(LoggerRegistry* pRegistry) : tObject(pRegistry) {}
    ~ConsoleHolder();
};
struct FileHolder : FileCounts
{
    union { FileLogger tObject; };          // 0x10

    __forceinline FileHolder(LoggerRegistry* pRegistry, const Value_141311330* pHost, const StringView* pFile) : tObject(pRegistry, pHost, pFile) {}
    ~FileHolder();
};
template <class T>
struct Shared
{
    void* pObject;                          // 0x00
    Counts* pCounts;                        // 0x08

    __forceinline Shared() : pObject(nullptr), pCounts(nullptr) {}
    __forceinline void Set(void* p, Counts* q)
    {
        Counts* const pOld = pCounts;
        pObject = p;
        pCounts = q;
        if (pOld)
            pOld->Release();
    }
    template <class... Args>
    __forceinline void Make(const Args&... tArgs)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(T), 16);
        T* pHolder = pMemory ? new (pMemory) T(tArgs...) : nullptr;
        Set(&pHolder->tObject, pHolder);
    }
};

// Sets up the loggers that the settings under "Debug" ask for. It is a logger itself.
struct DebugLoggerBase : Object, Logger
{
    LoggerRegistry* pTarget;                // 0x40

    __forceinline DebugLoggerBase(LoggerRegistry* pRegistryIn) : Logger(pRegistryIn, Text_141311330("Debug", 5)), pTarget(pRegistryIn)
    {
        Object::pVtbl = g_000000014170C1F8;
        Logger::pVtbl = g_000000014170C200;
    }
};
struct DebugLogger : DebugLoggerBase
{
    Value_141311330 tHost;                  // 0x48
    ConfigVar_141311330 tConsole;           // 0x70
    ConfigVar_141311330 tConsolePrefix;     // 0x80
    ConfigVar_141311330 tLogOutput;         // 0x90
    ConfigVar_141311330 tFile;              // 0xA0
    ConfigVar_141311330 tHostName;          // 0xB0
    Shared<ConsoleHolder> tConsoleLogger;   // 0xC0
    Shared<FileHolder> tFileLogger;         // 0xD0
    bool bE0;                               // 0xE0

    DebugLogger(LoggerRegistry* pRegistryIn, const Value_141311330& tHostIn);
};

// 0x00000001412BAE90
DebugLogger::DebugLogger(LoggerRegistry* pRegistryIn, const Value_141311330& tHostIn)
    : DebugLoggerBase(pRegistryIn), tHost(tHostIn),
      tConsole(Text_141311330("Debug.Console", 13), false, Text_141311330("", 0), 0x11),
      tConsolePrefix(Text_141311330("Debug.ConsolePrefix", 19), false, Text_141311330("", 0), 0x11),
      tLogOutput(Text_141311330("Debug.LogOutput", 15), true, Text_141311330("", 0), 0x11),
      tFile(Text_141311330("Debug.File", 10), Value_141311330("", 0), Text_141311330("", 0), 0x11),
      tHostName(Text_141311330("Debug.HostName", 14), sub_00000001412E9F30(), Text_141311330("", 0), 0x14),
      bE0(false)
{
    if (tConsole.Get()->bValue)
        tConsoleLogger.Make(pRegistryIn);
    if (tFile.Get()->tText.nSize)
        tFileLogger.Make(pRegistryIn, &tHostIn, &tFile.Get()->tText);
    Listen();
}
