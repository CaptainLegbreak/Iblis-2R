// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)
#include <atomic>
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

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1413A0190() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_1413A0190(const Text_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_1413A0190()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};

// The value that a setting starts with.
struct Value_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_1413A0190() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Value_1413A0190(const Value_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Value_1413A0190()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};
struct ConfigVar_1413A0190;
struct Registry_1413A0190
{
    void sub_0000000141321270(const Text_1413A0190& tName, const Text_1413A0190& tDescription, Value_1413A0190 tDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141321270
    void sub_0000000141320630(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned int nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141320630
    void sub_0000000141320DA0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, double fDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141320DA0
    void sub_0000000141321040(const Text_1413A0190& tName, const Text_1413A0190& tDescription, bool bDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141321040
    void sub_000000014131FBD0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x000000014131FBD0
    void sub_00000001413214B0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x00000001413214B0
};
void* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs the others pass a pointer that it does not read
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
template <class T>
struct Atomic
{
    T volatile tValue;
    __forceinline operator T() const { return tValue; }
};
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

// A setting's value, shared by all that look at it.
struct State_1413A0190
{
    char aUnk00[0xA8];
    unsigned int nFlags;                    // 0xA8
    char aUnkAC[0x179 - 0xAC];
    bool bValue;                            // 0x179
    char aUnk17A[0x1A0 - 0x17A];
    StringView tText;                       // 0x1A0
};
// A setting that is looked up by name.
struct ConfigVar_1413A0190
{
    State_1413A0190* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline const State_1413A0190* Get() const
    {
        if (pState && (bool)((pState->nFlags >> 4) & 1) && (*(Atomic<long long>*)&g_0000000141EBD620))
            GetCurrentThreadId();
        return pState;
    }

    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, Value_1413A0190 tDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141321270(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const unsigned int& nDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141320630(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const double& fDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141320DA0(tName, tDescription, fDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const bool& bDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141321040(tName, tDescription, bDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const unsigned long long& nDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_000000014131FBD0(tName, tDescription, nDefault, nFlags, this);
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


Value_1413A0190 sub_0000000141378B80();   // 0x0000000141378B80
// iblis: differs its definition writes the returned string through the hidden result pointer

extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_00000001417320F0[];   // 0x00000001417320F0
extern const char g_00000001417320F0_Second[];   // 0x00000001417320F0
extern const char g_00000001417F81F8[];   // 0x00000001417F81F8
extern const char g_00000001417F97B0[];   // 0x00000001417F97B0
extern const char g_00000001417F97B8[];   // 0x00000001417F97B8
extern const char g_0000000141802AD8[];   // 0x0000000141802AD8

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

    __forceinline Object() : pVtbl(g_00000001417320E0) {}
};

// Takes log messages; it is listed in a registry under its name for as long as it lives.
struct Logger
{
    const void* pVtbl;                      // 0x00
    LoggerRegistry* pRegistry;              // 0x08
    Text_1413A0190 tName;                   // 0x10

    __forceinline void Listen() { pRegistry->Add(this); }
    __forceinline Logger(LoggerRegistry* pRegistryIn, const Text_1413A0190& tNameIn) : pVtbl(g_00000001417F81F8), pRegistry(pRegistryIn), tName(tNameIn) {}
};

// Writes log messages to the console.
struct ConsoleLoggerBase : Logger
{
    __forceinline ConsoleLoggerBase(LoggerRegistry* pRegistryIn) : Logger(pRegistryIn, Text_1413A0190("Console", 7)) { pVtbl = g_0000000141802AD8; }
};
struct ConsoleLogger : ConsoleLoggerBase
{
    ConfigVar_1413A0190 tDisplayLines;      // 0x38

    __forceinline ConsoleLogger(LoggerRegistry* pRegistryIn)
        : ConsoleLoggerBase(pRegistryIn), tDisplayLines(Text_1413A0190("ConsoleLogger.DisplayLines", 26), true, Text_1413A0190("Display code line in Console output", 35), 0x11)
    {
        Listen();
    }
};

// Writes log messages to a file.
struct FileLogger
{
    char aUnk00[0x140];

    FileLogger(LoggerRegistry* pRegistry, const Value_1413A0190* pHost, const StringView* pFile);   // 0x000000014139B400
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
    __forceinline ConsoleCounts() { pVtbl = g_00000001417320F0; }
};
struct FileCounts : Counts
{
    __forceinline FileCounts() { pVtbl = g_00000001417320F0_Second; }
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

    __forceinline FileHolder(LoggerRegistry* pRegistry, const Value_1413A0190* pHost, const StringView* pFile) : tObject(pRegistry, pHost, pFile) {}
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

    __forceinline DebugLoggerBase(LoggerRegistry* pRegistryIn) : Logger(pRegistryIn, Text_1413A0190("Debug", 5)), pTarget(pRegistryIn)
    {
        Object::pVtbl = g_00000001417F97B0;
        Logger::pVtbl = g_00000001417F97B8;
    }
};
// The callee, whose body the link knew here.
namespace
{
struct DebugLogger : DebugLoggerBase
{
    Value_1413A0190 tHost;                  // 0x48
    ConfigVar_1413A0190 tConsole;           // 0x70
    ConfigVar_1413A0190 tConsolePrefix;     // 0x80
    ConfigVar_1413A0190 tLogOutput;         // 0x90
    ConfigVar_1413A0190 tFile;              // 0xA0
    ConfigVar_1413A0190 tHostName;          // 0xB0
    Shared<ConsoleHolder> tConsoleLogger;   // 0xC0
    Shared<FileHolder> tFileLogger;         // 0xD0
    bool bE0;                               // 0xE0

    __declspec(noinline) DebugLogger(LoggerRegistry* pRegistryIn, const Value_1413A0190& tHostIn);
};
}


// 0x0000000141341930
DebugLogger::DebugLogger(LoggerRegistry* pRegistryIn, const Value_1413A0190& tHostIn)
    : DebugLoggerBase(pRegistryIn), tHost(tHostIn),
      tConsole(Text_1413A0190("Debug.Console", 13), false, Text_1413A0190("", 0), 0x11),
      tConsolePrefix(Text_1413A0190("Debug.ConsolePrefix", 19), false, Text_1413A0190("", 0), 0x11),
      tLogOutput(Text_1413A0190("Debug.LogOutput", 15), true, Text_1413A0190("", 0), 0x11),
      tFile(Text_1413A0190("Debug.File", 10), Value_1413A0190("", 0), Text_1413A0190("", 0), 0x11),
      tHostName(Text_1413A0190("Debug.HostName", 14), sub_0000000141378B80(), Text_1413A0190("", 0), 0x14),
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
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

extern void* g_00000001417F6E20[];   // 0x00000001417F6E20

// The object a tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
};

// A blz::function-style callback slot: bit 0 set means a heap pointer (1 alone is empty), clear means the object
// lives in the slot.
struct Slot_141314010
{
    unsigned long long nValue;
    int aStorage[8];

    Slot_141314010()
    {
        nValue = 1;
        for (int i = 0; i < 8; ++i)
            aStorage[i] = 0;
    }
    explicit Slot_141314010(void** pVtbl) { nValue = (unsigned long long)pVtbl; }
    Slot_141314010(Slot_141314010&& tOther) { nValue = 1; sub_000000014008F8C0(&nValue, &tOther.nValue); }
    ~Slot_141314010()
    {
        IPayload_14008F8C0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    Slot_141314010& operator=(Slot_141314010&& tOther)
    {
        IPayload_14008F8C0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
        sub_000000014008F8C0(&nValue, &tOther.nValue);
        return *this;
    }
    IPayload_14008F8C0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this;
    }
};

class __declspec(novtable) RefCount_141313C50
{
public:
    RefCount_141313C50() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* GetDeleter();   // 0x0000000140087430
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
    RefCount_141313C50* pRefCount;    // 0x08

    SharedRef() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef(T* p, RefCount_141313C50* c) : pObject(p), pRefCount(c) {}
    SharedRef(SharedRef&& o) : pObject(o.pObject), pRefCount(o.pRefCount) { o.pObject = nullptr; o.pRefCount = nullptr; }
    ~SharedRef()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(SharedRef& o)
    {
        T* p = pObject; pObject = o.pObject; o.pObject = p;
        RefCount_141313C50* c = pRefCount; pRefCount = o.pRefCount; o.pRefCount = c;
    }
    SharedRef& operator=(SharedRef&& o)
    {
        SharedRef(static_cast<SharedRef&&>(o)).Swap(*this);
        return *this;
    }
};

// The callback that a service brings along.
Slot_141314010 sub_000000014131A4B0(const SharedRef<DebugLogger>& tService);   // 0x000000014131A4B0
// iblis: differs its definition returns the object that this slot holds
// Builds an empty callback and move-assigns a fresh one into it; returns it, or the default handler when it is empty.
// (like sub_0000000141314010)
__forceinline Slot_141314010 MakeCallback(const SharedRef<DebugLogger>& tService)
{
    Slot_141314010 tSlot;
    tSlot = sub_000000014131A4B0(tService);
    if (!tSlot.Get())
        return Slot_141314010(g_00000001417F6E20);
    return static_cast<Slot_141314010&&>(tSlot);
}

// The service's control block.
struct ServiceCount_1413102F0 : RefCount_141313C50
{
    union { DebugLogger tObject; };         // 0x10

    __forceinline ServiceCount_1413102F0(LoggerRegistry* pRegistry, const Value_1413A0190& tHost) : tObject(pRegistry, tHost) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400784A0
    void Destroy() override;   // 0x0000000140087420
    void DeleteThis() override;   // 0x0000000140087400
};

// The make_shared control block: counts, then the object in place.
template <class T> struct RefCountObject : RefCount_141313C50
{
    union { T tObject; };         // 0x10

    template <class... A> RefCountObject(A&... a) : tObject(a...) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400784A0
    void Destroy() override;   // 0x0000000140087420
    void DeleteThis() override;   // 0x0000000140087400
    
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
    tResult.pRefCount = reinterpret_cast<RefCount_141313C50*>(pRep);
    return tResult;
}

extern const char g_00000001417F6E50[];   // 0x00000001417F6E50
struct Holder_1413102F0
{
    const void* pVtbl;                        // 0x00
    SharedRef<DebugLogger> tService;    // 0x08

    Holder_1413102F0() : pVtbl(g_00000001417F6E50) {}
};

struct Text_141313CF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_141313CF0(const Text_141313CF0&);
    ~Text_141313CF0() {}
};
Text_141313CF0 sub_0000000141313CF0();   // 0x0000000141313CF0

struct ObjectRef_1413102F0
{
    Holder_1413102F0* pObject;
    RefCount_141313C50* pRefCount;

    ObjectRef_1413102F0(const SharedRef<Holder_1413102F0>& o)
    {
        pObject = o.pObject;
        pRefCount = o.pRefCount;
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
};
struct Owner_141313C50
{
    Text_141313CF0 tText;                     // 0x00
    Slot_141314010 tCallback;                 // 0x28
    ObjectRef_1413102F0 tHolder;               // 0x50
    int nState;                               // 0x60

    __forceinline Owner_141313C50(const SharedRef<Holder_1413102F0>& o)
        : tText(sub_0000000141313CF0()), tCallback(MakeCallback(o.pObject->tService)), tHolder(o), nState(0) {}
    ~Owner_141313C50();   // 0x0000000141313C50
};

struct Entry_141313EB0;
struct Vector_141313EB0
{
    void* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;

    Entry_141313EB0& EmplaceBack(const Entry_141313EB0& tValue);   // 0x0000000141313EB0
};

struct Registry_1413102F0
{
    char pad00[0x48];
    Vector_141313EB0 tList;         // 0x48

    DebugLogger* sub_00000001413102F0(LoggerRegistry* pRegistry, const Value_1413A0190& tHost);
};

// 0x00000001413102F0
DebugLogger* Registry_1413102F0::sub_00000001413102F0(LoggerRegistry* pRegistry, const Value_1413A0190& tHost)
{
    SharedRef<Holder_1413102F0> tHolder = MakeShared<Holder_1413102F0>();
    tHolder.pObject->tService = MakeShared<DebugLogger, ServiceCount_1413102F0>(pRegistry, tHost);
    tList.EmplaceBack(reinterpret_cast<const Entry_141313EB0&>(static_cast<const Owner_141313C50&>(Owner_141313C50(tHolder))));
    return tHolder.pObject->tService.pObject;
}
