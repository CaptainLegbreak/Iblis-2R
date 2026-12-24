// iblis: std:c++17
#include <chrono>
#include <atomic>
#include <new>
// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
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
// A default given by value, as its own type.
struct IntDefault { int nValue; };
struct ConfigVar_141311330;
struct Registry_141311330
{
    void sub_000000014129B130(const Text_141311330& tName, const Text_141311330& tDescription, IntDefault tDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129B130
    void sub_000000014129A320(const Text_141311330& tName, const Text_141311330& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129A320
    void sub_000000014129ACC0(const Text_141311330& tName, const Text_141311330& tDescription, Value_141311330 tDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129ACC0
    void sub_000000014129A080(const Text_141311330& tName, const Text_141311330& tDescription, unsigned int nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129A080
    void sub_000000014129A7F0(const Text_141311330& tName, const Text_141311330& tDescription, double fDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129A7F0
    void sub_000000014129AA90(const Text_141311330& tName, const Text_141311330& tDescription, bool bDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129AA90
    void sub_0000000141299620(const Text_141311330& tName, const Text_141311330& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x0000000141299620
    void sub_000000014129AF00(const Text_141311330& tName, const Text_141311330& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_141311330* pVar);   // 0x000000014129AF00
};
void* sub_00000001412959D0();   // 0x00000001412959D0
// iblis: differs the others pass a pointer that it does not read
struct State_141311330;
struct Map_140B89240;
struct String_140C2E2D0;
struct String_140B89240;
String_140B89240* sub_0000000140B89240(Map_140B89240* pMap, const String_140C2E2D0* pKey);   // 0x0000000140B89240
const StringView* sub_00000001404785B0(const String_1400357E0* pText, const StringView* pPrefix, const StringView* pSuffix);   // 0x00000001404785B0
// iblis: differs open callee; prototype read from this call site
// What a setting is shown as.
struct Setting
{
    char a00[0xD8];
    char tProperties[0xF8 - 0xD8];          // 0xD8
    char sStyle[0x20];                      // 0xF8
};
// A setting that is looked up by name.
struct ConfigVar_141311330
{
    State_141311330* pState;               // 0x00
    void* pCounts;                          // 0x08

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
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const long long& nDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129AF00(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_141311330(const Text_141311330& tName, const int& nDefault, const Text_141311330& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129B130(tName, tDescription, IntDefault{ nDefault }, nFlags, this);
    }
protected:
    __forceinline ConfigVar_141311330() : pState(nullptr), pCounts(nullptr) {}
};
// A counter of the statistics page: it is listed under its name without "Stats.".
struct Counter : ConfigVar_141311330
{
    __forceinline Counter(const char* pName, unsigned long long nLength) : Counter(Text_141311330(pName, nLength), Text_141311330("", 0)) {}
    __forceinline Counter(const StringView& tView) : Counter(Text_141311330(tView.pData, tView.nSize), Text_141311330("", 0)) {}
    __forceinline Counter(const Text_141311330& tName, const Text_141311330& tDescription)
    {
        ((Registry_141311330*)sub_00000001412959D0())->sub_000000014129A320(tName, tDescription, 0, 8, this);
        {
            Text_141311330 sName(tName.pData, tName.nSize);
            const StringView tSuffix = { "", 0 };
            const StringView tPrefix = { "Stats.", 6 };
            const StringView* pShort = sub_00000001404785B0((const String_1400357E0*)&sName, &tPrefix, &tSuffix);
            char* pProperties = ((Setting*)pState)->tProperties;
            Text_141311330 sKey("name", 4);
            String_140B89240* pEntry = sub_0000000140B89240((Map_140B89240*)pProperties, (const String_140C2E2D0*)&sKey);
            ((String_1400357E0*)pEntry)->assign(pShort->pData, pShort->nSize);
        }
        ((String_1400357E0*)((Setting*)pState)->sStyle)->assign("Stats.Generic", 13);
    }
};
// An open hash table that starts empty.
struct Table_141311330
{
    unsigned long long nMinimum;            // 0x00
    void* pBuckets;                         // 0x08
    void* pEnd;                             // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Table_141311330() : nMinimum(8) { pBuckets = pEnd = nullptr; fMaxLoad = 1.0f; }
};

// A queue that starts empty.
struct Queue_141311330
{
    unsigned long long nBlock;              // 0x00
    void* a08[4];                           // 0x08

    __forceinline Queue_141311330() { a08[0] = nullptr; a08[1] = nullptr; a08[2] = nullptr; a08[3] = nullptr; nBlock = 1; }
};

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Storage_14006E5A0 { unsigned long long aWords[5]; };
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0
struct IPayload
{
    virtual void Destroy(int nFlags);
};
// A callable: a function object of up to 40 bytes stored in place, or a pointer to one on the heap (bit 0 of the first word).
struct Function_0000000140099550
{
    void* aWords[5];                        // 0x00

    __forceinline Function_0000000140099550() {}
    __forceinline Function_0000000140099550(const Function_0000000140099550& other)
    {
        aWords[0] = (void*)1;
        sub_000000014006E5A0((Storage_14006E5A0*)this, (Storage_14006E5A0*)&other);
    }
    __forceinline ~Function_0000000140099550()
    {
        IPayload* pObject = (*(unsigned char*)&aWords[0] & 1) ? (IPayload*)((unsigned long long)aWords[0] & ~1ull) : (IPayload*)this;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    Function_0000000140099550& operator=(Function_0000000140099550&& tOther);   // 0x00000001407659D0
};
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001417FA240[];   // 0x00000001417FA240
extern void* g_000000014170CB98[];   // 0x000000014170CB98
extern void* g_000000014170CC30[];   // 0x000000014170CC30
extern void* g_000000014170CB18[];   // 0x000000014170CB18

struct SchedulerModule;
struct MemberCall : Function_0000000140099550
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
    Text_141311330 tName;                   // 0x10
    int nMilliseconds;                      // 0x38
    Function_0000000140099550 tFunction;    // 0x40

    __forceinline Task_14134C4F0(SchedulerModule* pTheOwner, long long nTheId, const StringView& tTheName, int nEvery, const Function_0000000140099550& tCall)
        : pOwner(pTheOwner), nId(nTheId), tName(tTheName.pData, tTheName.nSize), nMilliseconds(nEvery), tFunction(tCall) {}
    __forceinline Task_14134C4F0(const Task_14134C4F0& other)
        : pOwner(other.pOwner), nId(other.nId), tName(other.tName), nMilliseconds(other.nMilliseconds), tFunction(other.tFunction) {}
    ~Task_14134C4F0();   // 0x000000014134C490
    // iblis: differs the task's destructor; the verified unit names it as a function taking the object
};
struct CallableBase_14134C4F0
{
    void** pVtbl;                           // 0x00

    __forceinline CallableBase_14134C4F0() { pVtbl = g_000000014162B7F8; }
};
struct __declspec(align(16)) Callable_14134C4F0 : CallableBase_14134C4F0
{
    Task_14134C4F0 tTask;                   // 0x08

    __forceinline Callable_14134C4F0(const Task_14134C4F0& tTheTask) : tTask(tTheTask) { pVtbl = g_00000001417FA240; }
};
struct Callback : Storage_14006E5A0
{
    Callback(const Callback& source);
    __forceinline Callback(Task_14134C4F0 tTask)
    {
        aWords[0] = 1;
        void* pMemory = sub_0000000140B3AC60()->Allocate(sizeof(Callable_14134C4F0), 16);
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
struct LogSource_141311330
{
    void* aData[2];

    __forceinline LogSource_141311330(const Text_141311330& tName, int nLevel) { sub_00000001412A3200(this, (String_1400357E0*)&tName, nLevel); }
    __forceinline LogSource_141311330(const char* pName, unsigned long long nLength, int nLevel) { sub_00000001412A3200(this, (String_1400357E0*)&(const Text_141311330&)Text_141311330(pName, nLength), nLevel); }
    __forceinline LogSource_141311330(const StringView& tView, int nLevel) { Text_141311330 tName(tView.pData, tView.nSize); sub_00000001412A3200(this, (String_1400357E0*)&tName, nLevel); }
    static void sub_00000001412A3200(void* pObject, String_1400357E0* pName, int nFlags);   // 0x00000001412A3200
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
    Function_0000000140099550 tUpdate;      // 0x60

    __forceinline void SetUpdate(Function_0000000140099550&& tCall) { tUpdate = (Function_0000000140099550&&)tCall; }
    __forceinline void SetUpdate2(Function_0000000140099550 tCall) { tUpdate = (Function_0000000140099550&&)tCall; }
};
struct D2FileTimeStrc { unsigned int dwLowDateTime, dwHighDateTime; };
union D2LargeTimeStrc { struct { unsigned int dwLow, dwHigh; }; unsigned long long qwValue; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868
// Microseconds since 1970.
inline long long Now()
{
    D2FileTimeStrc ft;
    g_0000000141C2D868(&ft);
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
    LogSource_141311330 tLog;               // 0x38
    void* pNow;                             // 0x48
    void* pLast;                            // 0x50
    ConfigVar_141311330 tStartTime;         // 0x58
    ConfigVar_141311330 tUptime;            // 0x68
    Counter tInstances;                     // 0x78
    CriticalSection tSection;               // 0x88
    volatile long long nLastId;             // 0xB0
    Tree tTimers;                           // 0xB8
    bool bE0;                               // 0xE0
    bool bE1;
    bool bE2;
    Table_141311330 tNames;                 // 0xE8
    Tree tTasks;                            // 0x108
    Vector tQueue;                          // 0x130
    Lock tLock;                             // 0x148
    Vector tNew;                            // 0x150

    SchedulerModule(Service* pTheService);
    __forceinline long long Repeat(const StringView& tName, int nMilliseconds, const Function_0000000140099550& tCall)
    {
        const long long nId = _InterlockedExchangeAdd64(&nLastId, 1) + 1;
        ((Owner_134D420*)this)->sub_000000014134D420(Callback(Task_14134C4F0(this, nId, tName, nMilliseconds, tCall)));
        return nId;
    }
    __forceinline long long RepeatText(const Text_141311330& tName, int nMilliseconds, const Function_0000000140099550& tCall) { return Repeat((const StringView&)tName, nMilliseconds, tCall); }
    __forceinline void Start() { Repeat((const StringView&)Text_141311330("SchedulerModule::UpTime", 23), 1000, MemberCall(g_000000014170CB18, this)); }
    __forceinline void StartUpdates(Service* pTo) { pTo->tUpdate = MemberCall(g_000000014170CC30, this); }
};

// 0x00000001412C4870
SchedulerModule::SchedulerModule(Service* pTheService)
    : pVtbl(g_000000014170CB98), pService(pTheService), tLog(Text_141311330("Scheduler", 9), 1), pNow(nullptr), pLast(nullptr),
      tStartTime(Text_141311330("Service.StartTime", 17), Now(), Text_141311330("Time service started up", 23), 0x14),
      tUptime(Text_141311330("Service.Uptime", 14), 0, Text_141311330("Time since service started up", 29), 0x14),
      tInstances(Text_141311330("Stats.Scheduler.Timer.InstanceCount", 35), Text_141311330("", 0)),
      nLastId(0), bE0(false), bE1(false), bE2(false)
{
    pTheService->tUpdate = MemberCall(g_000000014170CC30, this);
    Repeat((const StringView&)Text_141311330("SchedulerModule::UpTime", 23), 1000, MemberCall(g_000000014170CB18, this));
}
