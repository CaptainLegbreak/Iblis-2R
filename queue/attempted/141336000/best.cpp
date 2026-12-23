// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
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
    char aUnkAC[0x178 - 0xAC];
    unsigned char n178;                     // 0x178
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
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_Log
{
    void* aData[0x11];

    Writer_Log();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_Log
{
    Category_Log** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_Log tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    LogMessage_Log(Category_Log*& pCategory, int nTheLevel, const char* szFile, int nTheLine);   // 0x000000014132B450
    ~LogMessage_Log();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
__forceinline int MinLevel_Log()
{
    Category_Log* pCategory = (*(Category_Log**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && (*(Atomic<long long>*)&g_0000000141EBD620))
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
__forceinline bool IsLogged_Log(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_Log() <= nLevel && sub_0000000141329A30(nLevel);
}

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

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
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
// The two tables: the module's own and its update job's.
extern void* g_00000001417F8E08[];   // 0x00000001417F8E08
extern void* g_00000001417F8DD8[];   // 0x00000001417F8DD8

struct CurlModule;
struct UpdateJob : Callable
{
    __forceinline UpdateJob(CurlModule* pModule)
    {
        aStorage[0] = g_00000001417F8DD8;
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
    virtual void* Schedule(const Text_1413A0190& tName, int nMilliseconds, const Callable& tJob);
};
struct IFactory
{
    virtual void Slot0();
    virtual Name_28 Create();
};
struct Counts_141336000;
// Where log messages come from, by name.
struct LogSource_1413A0190
{
    Category_Log* pCategory;                // 0x00
    void* pCounts;                          // 0x08

    __forceinline LogSource_1413A0190(const Text_1413A0190& tName, int nLevel) { sub_00000001413297D0(this, (String_140035890*)&tName, nLevel); }
    static void sub_00000001413297D0(void* pObject, String_140035890* pName, int nFlags);   // 0x00000001413297D0
};
struct Holder_14132B360;
int sub_000000014132B360(Holder_14132B360* pHolder);   // 0x000000014132B360
// iblis: differs the byte it returns is widened there

__declspec(noreturn) void sub_00000001413995E0(const char* pszExpression, const char* pszFile, int nLine);   // 0x00000001413995E0

// curl: the calls the module makes.
int sub_0000000140B760A0(long long nFlags, bool bAll);   // 0x0000000140B760A0
void* sub_0000000140B76810();   // 0x0000000140B76810
int sub_0000000140B7A110(void* pMulti, int nOption, ...);   // 0x0000000140B7A110

sub_0000000140326C60_Stream* sub_00000001413295D0(sub_0000000140326C60_Stream* pThis, const char* pText);   // 0x00000001413295D0
// An int with its width and fill character.
struct Padded_14132FAC0
{
    const int* pValue;                      // 0x00
    unsigned char nFlags;                   // 0x08
    long long nWidth;                       // 0x10
    char nFill;                             // 0x18
};
sub_0000000140326C60_Stream* sub_000000014132FAC0(sub_0000000140326C60_Stream* pStream, const Padded_14132FAC0& tPadded);   // 0x000000014132FAC0
struct Obj { void* p; int n; void* q; char f; };
// 0x000000014132FAA0
static __declspec(noinline) Obj* sub_000000014132FAA0(Obj* o, void* p, void* unused, void* q, char f)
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
    LogSource_1413A0190 tLog;               // 0x10
    Name_28 tName;                          // 0x20
    ConfigVar_1413A0190 tConnectTimeout;    // 0x48
    ConfigVar_1413A0190 tTimeout;           // 0x58
    ConfigVar_1413A0190 tHttp2;             // 0x68
    void* pMulti;                           // 0x78
    void* pJob;                             // 0x80
    int nRetries;                           // 0x88
    Table_1413A0190 tRequests;              // 0x90
    Table_1413A0190 tHandles;               // 0xB0

    CurlModule(IScheduler* pTheScheduler, IFactory* pFactory);
};

// 0x0000000141336000
CurlModule::CurlModule(IScheduler* pTheScheduler, IFactory* pFactory)
    : pVtbl(g_00000001417F8E08), pScheduler(pTheScheduler), tLog(Text_1413A0190("CurlManager", 11), 2), tName(pFactory->Create()),
      tConnectTimeout(Text_1413A0190("CurlManager.CurlConnectTimeoutSeconds", 37), 15u, Text_1413A0190("Total seconds to wait for connecting to server", 46), 0x11),
      tTimeout(Text_1413A0190("CurlManager.CurlTimeoutSeconds", 30), 60u, Text_1413A0190("Total seconds to wait for receiving all data", 44), 0x11),
      tHttp2(Text_1413A0190("CurlManager.Http2.Enabled", 25), true, Text_1413A0190("Enable http2 support", 20), 0x11),
      pMulti(nullptr), pJob(nullptr), nRetries(5)
{
    const int nError = sub_0000000140B760A0(0, true);
    if (nError)
    {
        if (sub_0000000141329AE0() && sub_000000014132B360((Holder_14132B360*)&tLog) <= 5 && sub_0000000141329A30(5))
        {
            LogMessage_Log tMessage(tLog.pCategory, 5, "", 0);
            sub_0000000140326C60_Stream* pStream = sub_00000001413295D0(tMessage.Stream(), "CURL was unable to initialize; error is ");
            const int nValue = nError;
            Obj tPadded;
            sub_000000014132FAC0(pStream, *(const Padded_14132FAC0*)sub_000000014132FAA0(&tPadded, (void*)&nValue, pStream, nullptr, ' '));
        }
        sub_00000001413995E0("", "", 0);
    }
    pMulti = sub_0000000140B76810();
    if (tHttp2.Get()->bValue)
        sub_0000000140B7A110(pMulti, 3, 2);
    pJob = pScheduler->Schedule(Text_1413A0190("CurlModule::Update", 18), 10, UpdateJob(this));
}
