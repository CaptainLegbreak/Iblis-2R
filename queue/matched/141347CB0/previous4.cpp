// iblis: std:c++17
#include <atomic>
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)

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

struct Sink_141347CB0
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_141347CB0
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_141347CB0* pSink;                 // 0x28
};
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
// iblis: differs the others only pass its address
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_141347CB0
{
    void* aData[0x11];

    Writer_141347CB0();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_141347CB0
{
    Category_141347CB0** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_141347CB0 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_141347CB0(Category_141347CB0*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_141347CB0();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
inline int MinLevel_141347CB0()
{
    Category_141347CB0* pCategory = (*(Category_141347CB0**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141EBD620)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
__forceinline bool IsLogged_141347CB0(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_141347CB0() <= nLevel && sub_0000000141329A30(nLevel);
}

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_141347CB0 if (IsLogged_141347CB0(4)) *LogMessage_141347CB0((*(Category_141347CB0**)g_0000000141EBD570), 4, "", 0).Stream()

#include <new>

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

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
struct Mutex_141347CB0
{
    void* pLock;
    __forceinline void Lock() { AcquireSRWLockExclusive(this); }
    __forceinline void Unlock() { ReleaseSRWLockExclusive(this); }
};
// The shared counts of an object.
struct __declspec(novtable) Counts_141347CB0
{
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    __forceinline Counts_141347CB0() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* GetDeleter();   // 0x0000000140087430
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    __forceinline void AddWeak() { nWeaks.fetch_add(1); }
    __forceinline void ReleaseWeak()
    {
        if (nWeaks.fetch_sub(1) == 1)
            DeleteThis();
    }
    __forceinline void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                DeleteThis();
        }
    }
};

struct Array_1401048D0
{
    char* data;                             // 0x00
    unsigned long long size;                // 0x08
    unsigned long long capacity;            // 0x10
    __forceinline char* begin() { return data; }
    __forceinline char* end() { return begin() + size; }
};
void sub_0000000140644C80(Array_1401048D0* pArray, unsigned long long nCapacity);   // 0x0000000140644C80
void sub_000000014024D890(Array_1401048D0* pArray, char* pWhere, const char* pBegin, const char* pEnd);   // 0x000000014024D890
// iblis: differs the same array under this file's name
// A packet: it can hand out references to itself, and owns its bytes.
struct Packet_141347CB0
{
    Packet_141347CB0* pSelf;               // 0x00
    Counts_141347CB0* pSelfCounts;         // 0x08
    Array_1401048D0 tData;                  // 0x10

    __forceinline Packet_141347CB0(const char* pData, unsigned int nSize) : pSelf(nullptr), pSelfCounts(nullptr)
    {
        tData.data = nullptr;
        tData.size = 0;
        tData.capacity = 0;
        sub_0000000140644C80(&tData, nSize);
        sub_000000014024D890(&tData, tData.end(), pData, pData + nSize);
    }
};
struct Holder_141347CB0 : Counts_141347CB0
{
    Packet_141347CB0 tObject;              // 0x10

    __forceinline Holder_141347CB0(const char* pData, unsigned int nSize) : tObject(pData, nSize) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400874E0
    void Destroy() override;   // 0x0000000141349280
    void DeleteThis() override;   // 0x0000000140087400
};
struct AllocatorSlots_141347CB0
{
    void* pSlot0;
    void* (*Allocate)(IAllocator* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
__forceinline void* Allocate_141347CB0(IAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment)
{
    return (*(AllocatorSlots_141347CB0**)pAllocator)->Allocate(pAllocator, nSize, nAlignment);
}
__forceinline Holder_141347CB0* MakeHolder_141347CB0(const char* const& pData, const unsigned int& nSize)
{
    void* pMemory = Allocate_141347CB0(GetAllocator(), sizeof(Holder_141347CB0), 16);
    return pMemory ? new (pMemory) Holder_141347CB0(pData, nSize) : nullptr;
}
struct Handle_14090FB40
{
    Packet_141347CB0* pObject;             // 0x00
    Counts_141347CB0* pCounts;             // 0x08

    __forceinline Handle_14090FB40(Packet_141347CB0* p, Counts_141347CB0* c) : pObject(p), pCounts(c)
    {
        if (p)
        {
            if (c)
                c->AddWeak();
            Counts_141347CB0* pOld = p->pSelfCounts;
            p->pSelf = p;
            p->pSelfCounts = c;
            if (pOld)
                pOld->ReleaseWeak();
        }
    }
};
struct Queue_141346C30;
struct Map_141349C00
{
    Queue_141346C30* Get(const unsigned long long& nKey);   // 0x0000000141349C00
};
struct Queue_141346C30
{
    void Push(const Handle_14090FB40& tValue);   // 0x0000000141346C30
};
struct Bytes_141347CB0
{
    const char* pData;                      // 0x00
    void* p08;                              // 0x08
    unsigned int nSize;                     // 0x10
};
struct Channel_141347CB0
{
    char pad000[0x138];
    Map_141349C00 tQueues;                  // 0x138
    char pad139[0x180 - 0x139];
    Mutex_141347CB0 tMutex;                // 0x180

    void OnReceived(unsigned long long nConnection, const Bytes_141347CB0& tBytes);
};
// Puts a received packet into its connection's queue.
// 0x0000000141347CB0
void Channel_141347CB0::OnReceived(unsigned long long nConnection, const Bytes_141347CB0& tBytes)
{
    if (nConnection == 0)
    {
        LOG_ERROR_141347CB0 << "Received incoming packets but without an associated connection. This is unexpected and the packets will be dropped.";
        return;
    }
    tMutex.Lock();
    {
        Queue_141346C30* pQueue = tQueues.Get(nConnection);
        unsigned int nSize = tBytes.nSize;
        const char* pData = tBytes.pData;
        Holder_141347CB0* pHolder = MakeHolder_141347CB0(pData, nSize);
        Handle_14090FB40 tPacket(&pHolder->tObject, pHolder);
        pQueue->Push(*(const Handle_14090FB40*)(&tPacket));
        // non-original: the release is written out; the original's reference releases from its registers here
        if (pHolder)
            pHolder->Release();
    }
    tMutex.Unlock();
}


