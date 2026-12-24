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
struct State_141311330;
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
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
template <class T>
struct Atomic
{
    T volatile tValue;
    __forceinline operator T() const { return tValue; }
};
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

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

    __forceinline LogMessage_Log(Category_Log*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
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

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const StringView& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const char (&szText)[N])
{
    return *sub_00000001402DD770(&tStream, szText, N - 1);
}
#define LOG_ERROR_Log if (IsLogged_Log(4)) *LogMessage_Log((*(Category_Log**)g_0000000141DCE1A0), 4, "", 0).Stream()

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const Text_141311330& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct RefCount_1412BFEC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C

    // True when nothing looks at the counts any more either.
    __forceinline bool DestroyObject()
    {
        Destroy();
        return nWeaks.fetch_add(-1) + -1 == 0;
    }
    __forceinline bool IsUsed() const { return nUses.load() != 0; }
};
// One read that waits to be handed on.
struct PendingRead
{
    char a00[0x10];
    void* pData;                            // 0x10
    unsigned int nSize;                     // 0x18
};
struct SharedPtr_1412BFEC0
{
    PendingRead* pObject;                   // 0x00
    RefCount_1412BFEC0* pRep;               // 0x08

    __forceinline SharedPtr_1412BFEC0() : pObject(0), pRep(0) {}
    __forceinline ~SharedPtr_1412BFEC0()
    {
        if (pRep && pRep->nUses.fetch_add(-1) == 1 && pRep->DestroyObject())
            pRep->DeleteThis();
    }
    __forceinline PendingRead* operator->() const { return pObject; }
    __forceinline void Swap(SharedPtr_1412BFEC0& t)
    {
        PendingRead* const p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_1412BFEC0* const r = pRep;
        pRep = t.pRep;
        t.pRep = r;
    }
    __forceinline void Reset() { SharedPtr_1412BFEC0 tNone; Swap(tNone); }
};
struct Queue_1412BFEC0;
void sub_00000001412BFEC0(Queue_1412BFEC0* pThis);   // 0x00000001412BFEC0
struct Handle_14089E520;
struct Queue_1412C00F0
{
    bool sub_00000001412C00F0(Handle_14089E520* pOut);   // 0x00000001412C00F0
};
struct Queue_1346940;
bool sub_00000001412BFC50(Queue_1346940* self, unsigned long long* out);   // 0x00000001412BFC50

struct Tagged
{
    void* pNode;                            // 0x00
    long long nTag;                         // 0x08
};
__forceinline Tagged LoadTagged(Tagged* p)
{
    Tagged t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}
// A lock-free queue: it is empty when head and tail are the same node.
struct Queue
{
    alignas(16) Tagged tTail;               // 0x00
    alignas(16) Tagged tHead;               // 0x10
    char a20[0x20];

    __forceinline bool IsEmpty()
    {
        alignas(16) const Tagged tFirst = LoadTagged(&tHead);
        alignas(16) const Tagged tLast = LoadTagged(&tTail);
        return tFirst.pNode == tLast.pNode;
    }
};
struct Owner_1412BEE10;
bool sub_00000001412BEE10(Owner_1412BEE10* pOwner, void* pArg, unsigned int nCount);   // 0x00000001412BEE10
void sub_00000001412BD990(void* pThis);   // 0x00000001412BD990
// iblis: differs its body reads the first argument alone

struct Connection
{
    void* p00;                              // 0x00
    void* pHandler;                         // 0x08
    char a10[0x170 - 0x10];
    Queue tFreed;                           // 0x170
    char a1B0[0x210 - 0x1B0];
    Queue tReads;                           // 0x210

    __forceinline bool Handle(const SharedPtr_1412BFEC0& t) { return sub_00000001412BEE10((Owner_1412BEE10*)this, t->pData, t->nSize); }
};
struct WeakConnection
{
    Connection* pObject;                    // 0x00
    void* p08;                              // 0x08
    RefCount_1412BFEC0* pRep;               // 0x10

    __forceinline bool IsGone() const { return pRep ? !pRep->IsUsed() : true; }
};
struct ReadJob
{
    WeakConnection tConnection;             // 0x00

    void Run();
};

// Hands the connection's waiting reads to its handler; when one can't be handled, the connection is closed and the rest is dropped.
// 0x00000001412BE9A0
void ReadJob::Run()
{
    if (tConnection.IsGone())
        return;
    if (tConnection.pObject->tReads.IsEmpty())
        return;
    Connection* const pTo = tConnection.pObject;
    if (!pTo->pHandler)
        return;
    SharedPtr_1412BFEC0 tRead;
    do
    {
        if (((Queue_1412C00F0*)&tConnection.pObject->tReads)->sub_00000001412C00F0((Handle_14089E520*)&tRead))
        {
            if (!pTo->Handle(tRead))
            {
                sub_00000001412BD990(tConnection.pObject);
                break;
            }
        }
        else
        {
            if (sub_00000001412A3530() && MinLevel_Log() <= 4 && sub_00000001412A3480(4))
                *LogMessage_Log((*(Category_Log**)g_0000000141DCE1A0), 4, "", 0).Stream() << "Unable to dequeue pending read. This will be dropped.";
        }
        tRead.Reset();
    } while (!tConnection.pObject->tReads.IsEmpty());
    sub_00000001412BFEC0((Queue_1412BFEC0*)&tConnection.pObject->tReads);
    unsigned long long nDropped;
    while (sub_00000001412BFC50((Queue_1346940*)&pTo->tFreed, &nDropped))
    {
    }
}
