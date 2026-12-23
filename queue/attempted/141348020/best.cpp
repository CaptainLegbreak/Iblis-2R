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

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
template <class T>
struct Atomic
{
    T volatile tValue;
    __forceinline operator T() const { return tValue; }
};
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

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

    __forceinline LogMessage_Log(Category_Log*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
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

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_Log if (IsLogged_Log(4)) *LogMessage_Log((*(Category_Log**)g_0000000141EBD570), 4, "", 0).Stream()

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const Text_1413A0190& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
struct Lock
{
    void* p;

    __forceinline void Enter() { AcquireSRWLockExclusive(this); }
    __forceinline void Leave() { ReleaseSRWLockExclusive(this); }
};
struct ScopedLock
{
    Lock& tLock;

    __forceinline ScopedLock(Lock& t) : tLock(t) { tLock.Enter(); }
    __forceinline ~ScopedLock() { tLock.Leave(); }
};
// Counts the owners and watchers of a shared object.
struct RefCounts
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C
};
struct WeakOwner
{
    void* pObject;                          // 0x00
    RefCounts* pCounts;                     // 0x08

    __forceinline WeakOwner(const WeakOwner& t) : pObject(t.pObject), pCounts(t.pCounts) { if (pCounts) pCounts->nWeaks.fetch_add(1); }
    __forceinline WeakOwner(WeakOwner&& t) : pObject(t.pObject), pCounts(t.pCounts) { t.pObject = nullptr; t.pCounts = nullptr; }
    __forceinline ~WeakOwner() { if (pCounts && pCounts->nWeaks.fetch_add(-1) == 1) pCounts->DeleteThis(); }
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct IPayload
{
    virtual void Destroy(int nFlags);
};
struct TcpHostImpl;
struct Socket;
extern void* g_00000001417F9D88[];   // 0x00000001417F9D88
// What runs later: tells the host about the connection, if its owner is still there.
struct Connected
{
    TcpHostImpl* pHost;                     // 0x00
    Socket* pSocket;                        // 0x08
    void* pHandler;                         // 0x10
    WeakOwner tOwner;                       // 0x18
};
struct ConnectedCallable
{
    void** pVtbl;                           // 0x00
    Connected tFunction;                    // 0x08

    __forceinline ConnectedCallable(Connected&& t) : tFunction((Connected&&)t) { pVtbl = g_00000001417F9D88; }
};
// A callable: its object lies on the heap when it is too big (bit 0 of the first word).
struct Job
{
    unsigned long long nValue;              // 0x00
    char aStorage[32];                      // 0x08

    __forceinline Job(Connected&& t)
    {
        nValue = 1;
        IAllocator_415AEB00* const pAllocator = sub_0000000140BB4BD0();
        void* (*const pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = *(void* (**)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(char**)pAllocator + 8);
        void* pMemory = pfnAllocate(pAllocator, sizeof(ConnectedCallable), 16);
        if (pMemory != this)
            nValue = (unsigned long long)pMemory | 1;
        new (pMemory) ConnectedCallable((Connected&&)t);
    }
    __forceinline ~Job()
    {
        IPayload* pObject = (*(unsigned char*)&nValue & 1) ? (IPayload*)(nValue & ~1ull) : (IPayload*)this;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
struct Object_14134A760;
struct IScheduler
{
    virtual void Slot0();
    virtual Object_14134A760* Post(const Text_1413A0190& tName, const Job& tJob);
};
struct Iterator_14134A760
{
    void* pNode;                            // 0x00
    void* pBucket;                          // 0x08
    void* pEnd;                             // 0x10
};
struct InsertResult_14134A760
{
    Iterator_14134A760 it;                  // 0x00
    bool bInserted;                         // 0x18
};
struct Node
{
    Node* pNext;                            // 0x00
    unsigned long long nKey;                // 0x08
};
struct IdObjectMap_14134A760
{
    unsigned long long nBuckets;            // 0x00
    Node** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    InsertResult_14134A760 Emplace(const unsigned long long& key, Object_14134A760* const& value);   // 0x000000014134A760
    __forceinline Node* Find(const unsigned long long& nKey) const
    {
        if (!ppBuckets)
            return nullptr;
        unsigned long long nHash = nKey;
        nHash ^= nHash >> 33;
        nHash *= 0xff51afd7ed558ccdull;
        nHash ^= nHash >> 33;
        nHash *= 0xc4ceb9fe1a85ec53ull;
        nHash ^= nHash >> 33;
        Node** ppLink = &ppBuckets[nHash & (nBuckets - 1)];
        for (Node* p = *ppLink; p; p = *ppLink)
        {
            if (nKey == p->nKey)
                break;
            ppLink = &p->pNext;
        }
        return *ppLink;
    }
};
struct TcpHostBase
{
    void* pVtbl;                            // 0x00
};
// The listener's part of the host.
struct ISocketListener
{
    void* pVtbl;                            // 0x00
    IScheduler* pScheduler;                 // 0x08
    char a10[0x118 - 0x10];
    IdObjectMap_14134A760 tJobs;            // 0x118
    char a138[0x178 - 0x138];
    Lock tLock;                             // 0x178
    char a180[8];
    Lock tJobLock;                          // 0x188
    WeakOwner tOwner;                       // 0x190

    void sub_0000000141348020(void* pUnused, Socket* pSocket, void* pHandler);
};

// A new connection came in: a job tells the host about it, one per socket.
// 0x0000000141348020
void ISocketListener::sub_0000000141348020(void* pUnused, Socket* pSocket, void* pHandler)
{
    if (!pSocket)
    {
        LOG_ERROR_Log << "bsSocketConnected callback was fired but with a null new connection. This is unexpected.";
        return;
    }
    ScopedLock tGuard(tLock);
    ScopedLock tJobGuard(tJobLock);
    if (!tJobs.Find((const unsigned long long&)pSocket))
    {
        const WeakOwner tKeep(tOwner);
        Object_14134A760* const pJob = pScheduler->Post(Text_1413A0190("TcpHostImpl::bsSocketConnected", 30), Job(Connected{ (TcpHostImpl*)((char*)this - 8), pSocket, pHandler, tKeep }));
        tJobs.Emplace((const unsigned long long&)pSocket, pJob);
    }
}
