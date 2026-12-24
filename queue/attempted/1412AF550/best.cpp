// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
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
    char aUnkAC[0x178 - 0xAC];
    unsigned char n178;                     // 0x178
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

extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)
struct Sink_Log
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_Log
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_Log* pSink;                 // 0x28
};
extern char g_0000000141DCE1A0[];   // 0x0000000141DCE1A0
bool sub_00000001412A3530();   // 0x00000001412A3530
bool sub_00000001412A3480(int nLevel);   // 0x00000001412A3480

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct Writer_Log
{
    void* aData[0x11];

    Writer_Log();   // 0x0000000140C04AF0
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_Log
{
    Category_Log** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_1400357E0 tCategory;             // 0x10
    String_1400357E0 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_Log tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    LogMessage_Log(Category_Log*& pCategory, int nTheLevel, const char* szFile, int nTheLine);   // 0x00000001412A4EA0
    ~LogMessage_Log();   // 0x00000001412A4F20
    __forceinline sub_00000001402DD770_Stream* Stream() { return (sub_00000001402DD770_Stream*)&tWriter; }
};
__forceinline int MinLevel_Log()
{
    Category_Log* pCategory = (*(Category_Log**)g_0000000141DCE1A0);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && (*(Atomic<long long>*)&g_0000000141DCE268))
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
__forceinline bool IsLogged_Log(int nLevel)
{
    return sub_00000001412A3530() && MinLevel_Log() <= nLevel && sub_00000001412A3480(nLevel);
}

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// What a job's function object can do.
struct IPayload
{
    virtual void Destroy(int nFlags);
};
// A callable of up to 40 bytes: bit 0 of its first word is set when the object lives on the heap.
struct Callable
{
    union
    {
        unsigned long long nValue;
        void* aStorage[5];
    };

    __forceinline Callable() {}
    __forceinline ~Callable()
    {
        IPayload* pObject = (*(unsigned char*)&nValue & 1) ? (IPayload*)(nValue & ~1ull) : (IPayload*)this;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
// The two tables: the module's own and its update job's.
extern void* g_000000014170B840[];   // 0x000000014170B840
extern void* g_000000014170B7D0[];   // 0x000000014170B7D0

struct CurlModule;
struct UpdateJob : Callable
{
    __forceinline UpdateJob(CurlModule* pModule)
    {
        aStorage[0] = g_000000014170B7D0;
        aStorage[1] = pModule;
    }
};
struct Name_28
{
    char a00[0x28];
    Name_28(const Name_28& other);
    ~Name_28();
};
struct IScheduler
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* Schedule(const Text_141311330& tName, int nMilliseconds, const Callable& tJob);
};
struct IFactory
{
    virtual void Slot0();
    virtual Name_28 Create();
};
struct Counts_1412AF550;
// Where log messages come from, by name.
struct LogSource_141311330
{
    Category_Log* pCategory;                // 0x00
    void* pCounts;                          // 0x08

    __forceinline LogSource_141311330(const Text_141311330& tName, int nLevel) { sub_00000001412A3200(this, (String_1400357E0*)&tName, nLevel); }
    static void sub_00000001412A3200(void* pObject, String_1400357E0* pName, int nFlags);   // 0x00000001412A3200
};
struct Holder_1412A4DB0;
int sub_00000001412A4DB0(Holder_1412A4DB0* pHolder);   // 0x00000001412A4DB0
// iblis: differs the byte it returns is widened there

__declspec(noreturn) void sub_000000014130A780(const char* pszExpression, const char* pszFile, int nLine);   // 0x000000014130A780

// curl: the calls the module makes.
int sub_0000000140AFC130(long long nFlags, bool bAll);   // 0x0000000140AFC130
void* sub_0000000140AFC8A0();   // 0x0000000140AFC8A0
int sub_0000000140B001A0(void* pMulti, int nOption, ...);   // 0x0000000140B001A0

sub_00000001402DD770_Stream* sub_00000001412A3000(sub_00000001402DD770_Stream* pThis, const char* pText);   // 0x00000001412A3000
// An int with its width and fill character.
struct Padded_1412A9510
{
    const int* pValue;                      // 0x00
    unsigned char nFlags;                   // 0x08
    long long nWidth;                       // 0x10
    char nFill;                             // 0x18
};
sub_00000001402DD770_Stream* sub_00000001412A9510(sub_00000001402DD770_Stream* pStream, const Padded_1412A9510& tPadded);   // 0x00000001412A9510
struct Obj { void* p; int n; void* q; char f; };
// 0x00000001412A94F0
static __declspec(noinline) Obj* sub_00000001412A94F0(Obj* o, void* p, void* unused, void* q, char f)
{
    o->p = p;
    o->n = 0;
    o->q = q;
    o->f = f;
    return o;
}

// Runs the transfers of all HTTP requests.
struct CurlModule
{
    void** pVtbl;                           // 0x00
    IScheduler* pScheduler;                 // 0x08
    LogSource_141311330 tLog;               // 0x10
    Name_28 tName;                          // 0x20
    ConfigVar_141311330 tConnectTimeout;    // 0x48
    ConfigVar_141311330 tTimeout;           // 0x58
    ConfigVar_141311330 tHttp2;             // 0x68
    void* pMulti;                           // 0x78
    void* pJob;                             // 0x80
    int nRetries;                           // 0x88
    Table_141311330 tRequests;              // 0x90
    Table_141311330 tHandles;               // 0xB0

    CurlModule(IScheduler* pTheScheduler, IFactory* pFactory);
};

// 0x00000001412AF550
CurlModule::CurlModule(IScheduler* pTheScheduler, IFactory* pFactory)
    : pVtbl(g_000000014170B840), pScheduler(pTheScheduler), tLog(Text_141311330("CurlManager", 11), 2), tName(pFactory->Create()),
      tConnectTimeout(Text_141311330("CurlManager.CurlConnectTimeoutSeconds", 37), 15u, Text_141311330("Total seconds to wait for connecting to server", 46), 0x11),
      tTimeout(Text_141311330("CurlManager.CurlTimeoutSeconds", 30), 60u, Text_141311330("Total seconds to wait for receiving all data", 44), 0x11),
      tHttp2(Text_141311330("CurlManager.Http2.Enabled", 25), true, Text_141311330("Enable http2 support", 20), 0x11),
      pMulti(nullptr), pJob(nullptr), nRetries(5)
{
    const int nError = sub_0000000140AFC130(0, true);
    if (nError)
    {
        if (sub_00000001412A3530() && sub_00000001412A4DB0((Holder_1412A4DB0*)&tLog) <= 5 && sub_00000001412A3480(5))
        {
            LogMessage_Log tMessage(tLog.pCategory, 5, "", 0);
            sub_00000001402DD770_Stream* pStream = sub_00000001412A3000(tMessage.Stream(), "CURL was unable to initialize; error is ");
            const int nValue = nError;
            Obj tPadded;
            sub_00000001412A9510(pStream, *(const Padded_1412A9510*)sub_00000001412A94F0(&tPadded, (void*)&nValue, pStream, nullptr, ' '));
        }
        sub_000000014130A780("", "", 0);
    }
    pMulti = sub_0000000140AFC8A0();
    if (tHttp2.Get()->bValue)
        sub_0000000140B001A0(pMulti, 3, 2);
    pJob = pScheduler->Schedule(Text_141311330("CurlModule::Update", 18), 10, UpdateJob(this));
}
