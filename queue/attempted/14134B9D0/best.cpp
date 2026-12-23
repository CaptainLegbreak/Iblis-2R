// iblis: std:c++17
#include <chrono>
#include <atomic>
#include <new>
// A string with its own storage.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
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
// A default given by value, as its own type.
struct IntDefault { int nValue; };
struct ConfigVar_1413A0190;
struct Registry_1413A0190
{
    void sub_00000001413216E0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, IntDefault tDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x00000001413216E0
    void sub_00000001413208D0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x00000001413208D0
    void sub_0000000141321270(const Text_1413A0190& tName, const Text_1413A0190& tDescription, Value_1413A0190 tDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141321270
    void sub_0000000141320630(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned int nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141320630
    void sub_0000000141320DA0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, double fDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141320DA0
    void sub_0000000141321040(const Text_1413A0190& tName, const Text_1413A0190& tDescription, bool bDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141321040
    void sub_000000014131FBD0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x000000014131FBD0
    void sub_00000001413214B0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x00000001413214B0
};
void* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs the others pass a pointer that it does not read
struct State_1413A0190;
struct Map_140C03CC0;
struct String_140CA9E50;
struct String_140C03CC0;
String_140C03CC0* sub_0000000140C03CC0(Map_140C03CC0* pMap, const String_140CA9E50* pKey);   // 0x0000000140C03CC0
const StringView* sub_00000001404C4530(const String_140035890* pText, const StringView* pPrefix, const StringView* pSuffix);   // 0x00000001404C4530
// iblis: differs open callee; prototype read from this call site
// What a setting is shown as.
struct Setting
{
    char a00[0xD8];
    char tProperties[0xF8 - 0xD8];          // 0xD8
    char sStyle[0x20];                      // 0xF8
};
// A setting that is looked up by name.
struct ConfigVar_1413A0190
{
    State_1413A0190* pState;               // 0x00
    void* pCounts;                          // 0x08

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
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const long long& nDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_00000001413214B0(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const int& nDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_00000001413216E0(tName, tDescription, IntDefault{ nDefault }, nFlags, this);
    }
protected:
    __forceinline ConfigVar_1413A0190() : pState(nullptr), pCounts(nullptr) {}
};
// A counter of the statistics page: it is listed under its name without "Stats.".
struct Counter : ConfigVar_1413A0190
{
    __forceinline Counter(const char* pName, unsigned long long nLength) : Counter(Text_1413A0190(pName, nLength), Text_1413A0190("", 0)) {}
    __forceinline Counter(const StringView& tView) : Counter(Text_1413A0190(tView.pData, tView.nSize), Text_1413A0190("", 0)) {}
    __forceinline Counter(const Text_1413A0190& tName, const Text_1413A0190& tDescription)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_00000001413208D0(tName, tDescription, 0, 8, this);
        {
            Text_1413A0190 sName(tName.pData, tName.nSize);
            const StringView tSuffix = { "", 0 };
            const StringView tPrefix = { "Stats.", 6 };
            const StringView* pShort = sub_00000001404C4530((const String_140035890*)&sName, &tPrefix, &tSuffix);
            char* pProperties = ((Setting*)pState)->tProperties;
            Text_1413A0190 sKey("name", 4);
            String_140C03CC0* pEntry = sub_0000000140C03CC0((Map_140C03CC0*)pProperties, (const String_140CA9E50*)&sKey);
            ((String_140035890*)pEntry)->assign(pShort->pData, pShort->nSize);
        }
        ((String_140035890*)((Setting*)pState)->sStyle)->assign("Stats.Generic", 13);
    }
};
// An open hash table that starts empty.
struct Table_1413A0190
{
    unsigned long long nMinimum;            // 0x00
    void* pBuckets;                         // 0x08
    void* pEnd;                             // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Table_1413A0190() : nMinimum(8) { pBuckets = pEnd = nullptr; fMaxLoad = 1.0f; }
};

// A queue that starts empty.
struct Queue_1413A0190
{
    unsigned long long nBlock;              // 0x00
    void* a08[4];                           // 0x08

    __forceinline Queue_1413A0190() { a08[0] = nullptr; a08[1] = nullptr; a08[2] = nullptr; a08[3] = nullptr; nBlock = 1; }
};

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Storage_1400781C0 { unsigned long long aWords[5]; };
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0
struct IPayload
{
    virtual void Destroy(int nFlags);
};
// A callable: a function object of up to 40 bytes stored in place, or a pointer to one on the heap (bit 0 of the first word).
struct Function_00000001400AA120
{
    void* aWords[5];                        // 0x00

    __forceinline Function_00000001400AA120() {}
    __forceinline Function_00000001400AA120(const Function_00000001400AA120& other)
    {
        aWords[0] = (void*)1;
        sub_00000001400781C0((Storage_1400781C0*)this, (Storage_1400781C0*)&other);
    }
    __forceinline ~Function_00000001400AA120()
    {
        IPayload* pObject = (*(unsigned char*)&aWords[0] & 1) ? (IPayload*)((unsigned long long)aWords[0] & ~1ull) : (IPayload*)this;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    Function_00000001400AA120& operator=(Function_00000001400AA120&& tOther);   // 0x00000001407D6AF0
};
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FA240[];   // 0x00000001417FA240
extern void* g_00000001417FA178[];   // 0x00000001417FA178
extern void* g_00000001417FA270[];   // 0x00000001417FA270
extern void* g_00000001417FA2D0[];   // 0x00000001417FA2D0

struct SchedulerModule;
struct MemberCall : Function_00000001400AA120
{
    __forceinline MemberCall(void** pTable, SchedulerModule* pModule)
    {
        aWords[0] = pTable;
        aWords[1] = pModule;
    }
};

// A repeated task: who runs it, its number, its name, how often and what it calls.
struct Task_14134C4F0
{
    SchedulerModule* pOwner;                // 0x00
    long long nId;                          // 0x08
    Text_1413A0190 tName;                   // 0x10
    int nMilliseconds;                      // 0x38
    Function_00000001400AA120 tFunction;    // 0x40

    __forceinline Task_14134C4F0(SchedulerModule* pTheOwner, long long nTheId, const StringView& tTheName, int nEvery, const Function_00000001400AA120& tCall)
        : pOwner(pTheOwner), nId(nTheId), tName(tTheName.pData, tTheName.nSize), nMilliseconds(nEvery), tFunction(tCall) {}
    __forceinline Task_14134C4F0(const Task_14134C4F0& other)
        : pOwner(other.pOwner), nId(other.nId), tName(other.tName), nMilliseconds(other.nMilliseconds), tFunction(other.tFunction) {}
    ~Task_14134C4F0();   // 0x000000014134C490
    // iblis: differs the task's destructor; the verified unit names it as a function taking the object
};
struct CallableBase_14134C4F0
{
    void** pVtbl;                           // 0x00

    __forceinline CallableBase_14134C4F0() { pVtbl = g_0000000141717548; }
};
struct __declspec(align(16)) Callable_14134C4F0 : CallableBase_14134C4F0
{
    Task_14134C4F0 tTask;                   // 0x08

    __forceinline Callable_14134C4F0(const Task_14134C4F0& tTheTask) : tTask(tTheTask) { pVtbl = g_00000001417FA240; }
};
struct Callback : Storage_1400781C0
{
    Callback(const Callback& source);
    __forceinline Callback(Task_14134C4F0 tTask)
    {
        aWords[0] = 1;
        void* pMemory = sub_0000000140BB4BD0()->Allocate(sizeof(Callable_14134C4F0), 16);
        if (pMemory != this)
            aWords[0] = (unsigned long long)pMemory | 1;
        new (pMemory) Callable_14134C4F0(tTask);
    }
};
struct Owner_134D420
{
    void sub_000000014134D420(Callback value);   // 0x000000014134D420
};
// Where log messages come from, by name.
struct LogSource_1413A0190
{
    void* aData[2];

    __forceinline LogSource_1413A0190(const Text_1413A0190& tName, int nLevel) { sub_00000001413297D0(this, (String_140035890*)&tName, nLevel); }
    __forceinline LogSource_1413A0190(const char* pName, unsigned long long nLength, int nLevel) { sub_00000001413297D0(this, (String_140035890*)&(const Text_1413A0190&)Text_1413A0190(pName, nLength), nLevel); }
    __forceinline LogSource_1413A0190(const StringView& tView, int nLevel) { Text_1413A0190 tName(tView.pData, tView.nSize); sub_00000001413297D0(this, (String_140035890*)&tName, nLevel); }
    static void sub_00000001413297D0(void* pObject, String_140035890* pName, int nFlags);   // 0x00000001413297D0
};
// An ordered map that starts empty.
struct Tree
{
    void* pRoot;                            // 0x00
    void* pFirst;                           // 0x08
    void* pLast;                            // 0x10
    unsigned char nColor;                   // 0x18
    unsigned long long nCount;              // 0x20

    __forceinline Tree() : pRoot(nullptr), pFirst(this), pLast(this), nColor(0), nCount(0) {}
};
struct Vector
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Vector() : pData(nullptr), nSize(0), nCapacity(0) {}
};
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* pSection);
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void* pLock);
struct CriticalSection
{
    void* aData[5];

    __forceinline CriticalSection() { InitializeCriticalSection(this); }
};
struct Lock
{
    void* pData;

    __forceinline Lock() { InitializeSRWLock(this); }
};
struct IScheduler
{
    virtual void Slot0();
};
struct Service
{
    char a00[0x60];
    Function_00000001400AA120 tUpdate;      // 0x60

    __forceinline void SetUpdate(Function_00000001400AA120&& tCall) { tUpdate = (Function_00000001400AA120&&)tCall; }
    __forceinline void SetUpdate2(Function_00000001400AA120 tCall) { tUpdate = (Function_00000001400AA120&&)tCall; }
};
struct D2FileTimeStrc { unsigned int dwLowDateTime, dwHighDateTime; };
union D2LargeTimeStrc { struct { unsigned int dwLow, dwHigh; }; unsigned long long qwValue; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40
// Microseconds since 1970.
inline long long Now()
{
    D2FileTimeStrc ft;
    g_0000000141D1CA40(&ft);
    D2LargeTimeStrc time;
    time.dwHigh = ft.dwHighDateTime;
    time.dwLow = ft.dwLowDateTime;
    typedef std::chrono::duration<long long, std::ratio<1, 10000000>> Ticks;
    std::chrono::nanoseconds t = Ticks((long long)time.qwValue);
    t -= Ticks(116444736000000000LL);
    return std::chrono::duration_cast<std::chrono::microseconds>(t).count();
}
extern "C" long long _InterlockedExchangeAdd64(long long volatile* pValue, long long nAdd);
#pragma intrinsic(_InterlockedExchangeAdd64)
struct SchedulerModule
{
    void** pVtbl;                           // 0x00
    Tree tModules;                          // 0x08
    Service* pService;                      // 0x30
    LogSource_1413A0190 tLog;               // 0x38
    void* pNow;                             // 0x48
    void* pLast;                            // 0x50
    ConfigVar_1413A0190 tStartTime;         // 0x58
    ConfigVar_1413A0190 tUptime;            // 0x68
    Counter tInstances;                     // 0x78
    CriticalSection tSection;               // 0x88
    volatile long long nLastId;             // 0xB0
    Tree tTimers;                           // 0xB8
    bool bE0;                               // 0xE0
    bool bE1;
    bool bE2;
    Table_1413A0190 tNames;                 // 0xE8
    Tree tTasks;                            // 0x108
    Vector tQueue;                          // 0x130
    Lock tLock;                             // 0x148
    Vector tNew;                            // 0x150

    SchedulerModule(Service* pTheService);
    __forceinline long long Repeat(const StringView& tName, int nMilliseconds, const Function_00000001400AA120& tCall)
    {
        const long long nId = _InterlockedExchangeAdd64(&nLastId, 1) + 1;
        ((Owner_134D420*)this)->sub_000000014134D420(Callback(Task_14134C4F0(this, nId, tName, nMilliseconds, tCall)));
        return nId;
    }
    __forceinline long long RepeatText(const Text_1413A0190& tName, int nMilliseconds, const Function_00000001400AA120& tCall) { return Repeat((const StringView&)tName, nMilliseconds, tCall); }
    __forceinline void Start() { Repeat((const StringView&)Text_1413A0190("SchedulerModule::UpTime", 23), 1000, MemberCall(g_00000001417FA2D0, this)); }
    __forceinline void StartUpdates(Service* pTo) { pTo->tUpdate = MemberCall(g_00000001417FA270, this); }
};

// 0x000000014134B9D0
SchedulerModule::SchedulerModule(Service* pTheService)
    : pVtbl(g_00000001417FA178), pService(pTheService), tLog(Text_1413A0190("Scheduler", 9), 1), pNow(nullptr), pLast(nullptr),
      tStartTime(Text_1413A0190("Service.StartTime", 17), Now(), Text_1413A0190("Time service started up", 23), 0x14),
      tUptime(Text_1413A0190("Service.Uptime", 14), 0, Text_1413A0190("Time since service started up", 29), 0x14),
      tInstances(Text_1413A0190("Stats.Scheduler.Timer.InstanceCount", 35), Text_1413A0190("", 0)),
      nLastId(0), bE0(false), bE1(false), bE2(false)
{
    pTheService->tUpdate = MemberCall(g_00000001417FA270, this);
    Repeat((const StringView&)Text_1413A0190("SchedulerModule::UpTime", 23), 1000, MemberCall(g_00000001417FA2D0, this));
}
