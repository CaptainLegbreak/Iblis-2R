// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)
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
// The callee, whose body the link knew here.
namespace
{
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

    __declspec(noinline) DebugLogger(LoggerRegistry* pRegistryIn, const Value_141311330& tHostIn);
};
}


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

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

extern void* g_0000000141709860[];   // 0x0000000141709860

// The object a tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
};

// A blz::function-style callback slot: bit 0 set means a heap pointer (1 alone is empty), clear means the object
// lives in the slot.
struct Slot_14128DA80
{
    unsigned long long nValue;
    int aStorage[8];

    Slot_14128DA80()
    {
        nValue = 1;
        for (int i = 0; i < 8; ++i)
            aStorage[i] = 0;
    }
    explicit Slot_14128DA80(void** pVtbl) { nValue = (unsigned long long)pVtbl; }
    Slot_14128DA80(Slot_14128DA80&& tOther) { nValue = 1; sub_000000014007FF80(&nValue, &tOther.nValue); }
    ~Slot_14128DA80()
    {
        IPayload_14007FF80* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    Slot_14128DA80& operator=(Slot_14128DA80&& tOther)
    {
        IPayload_14007FF80* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
        sub_000000014007FF80(&nValue, &tOther.nValue);
        return *this;
    }
    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }
};

class __declspec(novtable) RefCount_14128D6C0
{
public:
    RefCount_14128D6C0() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* void_vtable();   // 0x0000000140078600
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long nUses;             // 0x08
    long nWeaks;            // 0x0C

    bool IncrementIfNonZero()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};

// A shared reference: the object and its control block.
template <class T> struct SharedRef
{
    T* pObject;                       // 0x00
    RefCount_14128D6C0* pRefCount;    // 0x08

    SharedRef() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef(T* p, RefCount_14128D6C0* c) : pObject(p), pRefCount(c) {}
    SharedRef(SharedRef&& o) : pObject(o.pObject), pRefCount(o.pRefCount) { o.pObject = nullptr; o.pRefCount = nullptr; }
    ~SharedRef()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(SharedRef& o)
    {
        T* p = pObject; pObject = o.pObject; o.pObject = p;
        RefCount_14128D6C0* c = pRefCount; pRefCount = o.pRefCount; o.pRefCount = c;
    }
    SharedRef& operator=(SharedRef&& o)
    {
        SharedRef(static_cast<SharedRef&&>(o)).Swap(*this);
        return *this;
    }
};

// The callback that a service brings along.
Slot_14128DA80 sub_0000000141293F60(const SharedRef<DebugLogger>& tService);   // 0x0000000141293F60
// iblis: differs its definition returns the object that this slot holds
// Builds an empty callback and move-assigns a fresh one into it; returns it, or the default handler when it is empty.
// (like sub_000000014128DA80)
__forceinline Slot_14128DA80 MakeCallback(const SharedRef<DebugLogger>& tService)
{
    Slot_14128DA80 tSlot;
    tSlot = sub_0000000141293F60(tService);
    if (!tSlot.Get())
        return Slot_14128DA80(g_0000000141709860);
    return static_cast<Slot_14128DA80&&>(tSlot);
}

// The service's control block.
struct ServiceCount_141289D00 : RefCount_14128D6C0
{
    union { DebugLogger tObject; };         // 0x10

    __forceinline ServiceCount_141289D00(LoggerRegistry* pRegistry, const Value_141311330& tHost) : tObject(pRegistry, tHost) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014006E660
    void Destroy() override;   // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0
};

// The make_shared control block: counts, then the object in place.
template <class T> struct RefCountObject : RefCount_14128D6C0
{
    union { T tObject; };         // 0x10

    template <class... A> RefCountObject(A&... a) : tObject(a...) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014006E660
    void Destroy() override;   // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0
    
};
template <class T, class R = RefCountObject<T>, class... A> __forceinline SharedRef<T> MakeShared(A&... a)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(R), 0x10);
    R* pRep;
    if (!pMemory)
        pRep = nullptr;
    else
        pRep = new (pMemory) R(a...);
    SharedRef<T> tResult;
    tResult.pObject = &pRep->tObject;
    tResult.pRefCount = reinterpret_cast<RefCount_14128D6C0*>(pRep);
    return tResult;
}

extern const char g_0000000141709820[];   // 0x0000000141709820
struct Holder_141289D00
{
    const void* pVtbl;                        // 0x00
    SharedRef<DebugLogger> tService;    // 0x08

    Holder_141289D00() : pVtbl(g_0000000141709820) {}
};

struct Text_14128D760
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_14128D760(const Text_14128D760&);
    ~Text_14128D760() {}
};
Text_14128D760 sub_000000014128D760();   // 0x000000014128D760

struct ObjectRef_141289D00
{
    Holder_141289D00* pObject;
    RefCount_14128D6C0* pRefCount;

    ObjectRef_141289D00(const SharedRef<Holder_141289D00>& o)
    {
        pObject = o.pObject;
        pRefCount = o.pRefCount;
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
};
struct Owner_14128D6C0
{
    Text_14128D760 tText;                     // 0x00
    Slot_14128DA80 tCallback;                 // 0x28
    ObjectRef_141289D00 tHolder;               // 0x50
    int nState;                               // 0x60

    __forceinline Owner_14128D6C0(const SharedRef<Holder_141289D00>& o)
        : tText(sub_000000014128D760()), tCallback(MakeCallback(o.pObject->tService)), tHolder(o), nState(0) {}
    ~Owner_14128D6C0();   // 0x000000014128D6C0
};

struct Entry_14128D920;
struct Vector_14128D920
{
    void* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;

    Entry_14128D920& EmplaceBack(const Entry_14128D920& tValue);   // 0x000000014128D920
};

struct Registry_141289D00
{
    char pad00[0x48];
    Vector_14128D920 tList;         // 0x48

    DebugLogger* sub_0000000141289D00(LoggerRegistry* pRegistry, const Value_141311330& tHost);
};

// 0x0000000141289D00
DebugLogger* Registry_141289D00::sub_0000000141289D00(LoggerRegistry* pRegistry, const Value_141311330& tHost)
{
    SharedRef<Holder_141289D00> tHolder = MakeShared<Holder_141289D00>();
    tHolder.pObject->tService = MakeShared<DebugLogger, ServiceCount_141289D00>(pRegistry, tHost);
    tList.EmplaceBack(reinterpret_cast<const Entry_14128D920&>(static_cast<const Owner_14128D6C0&>(Owner_14128D6C0(tHolder))));
    return tHolder.pObject->tService.pObject;
}
