// iblis: std:c++17
#include <atomic>
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)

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

struct Sink_1412C0FC0
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_1412C0FC0
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_1412C0FC0* pSink;                 // 0x28
};
extern char g_0000000141DCE1A0[];   // 0x0000000141DCE1A0
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
bool sub_00000001412A3530();   // 0x00000001412A3530
bool sub_00000001412A3480(int nLevel);   // 0x00000001412A3480

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct Writer_1412C0FC0
{
    void* aData[0x11];

    Writer_1412C0FC0();   // 0x0000000140C04AF0
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_1412C0FC0
{
    Category_1412C0FC0** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_1400357E0 tCategory;             // 0x10
    String_1400357E0 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_1412C0FC0 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_1412C0FC0(Category_1412C0FC0*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_1412C0FC0();   // 0x00000001412A4F20
    __forceinline sub_00000001402DD770_Stream* Stream() { return (sub_00000001402DD770_Stream*)&tWriter; }
};
inline int MinLevel_1412C0FC0()
{
    Category_1412C0FC0* pCategory = (*(Category_1412C0FC0**)g_0000000141DCE1A0);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141DCE268)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
__forceinline bool IsLogged_1412C0FC0(int nLevel)
{
    return sub_00000001412A3530() && MinLevel_1412C0FC0() <= nLevel && sub_00000001412A3480(nLevel);
}

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const StringView& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const char (&szText)[N])
{
    return *sub_00000001402DD770(&tStream, szText, N - 1);
}
#define LOG_ERROR_1412C0FC0 if (IsLogged_1412C0FC0(4)) *LogMessage_1412C0FC0((*(Category_1412C0FC0**)g_0000000141DCE1A0), 4, "", 0).Stream()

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

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
struct Mutex_1412C0FC0
{
    void* pLock;
    __forceinline void Lock() { AcquireSRWLockExclusive(this); }
    __forceinline void Unlock() { ReleaseSRWLockExclusive(this); }
};
// The shared counts of an object.
struct __declspec(novtable) Counts_1412C0FC0
{
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    __forceinline Counts_1412C0FC0() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* GetDeleter();   // 0x0000000140078600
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

struct Array_1400E8220
{
    char* data;                             // 0x00
    unsigned long long size;                // 0x08
    unsigned long long capacity;            // 0x10
    __forceinline char* begin() { return data; }
    __forceinline char* end() { return begin() + size; }
};
void sub_00000001405D5310(Array_1400E8220* pArray, unsigned long long nCapacity);   // 0x00000001405D5310
void sub_0000000140208540(Array_1400E8220* pArray, char* pWhere, const char* pBegin, const char* pEnd);   // 0x0000000140208540
// iblis: differs the same array under this file's name
// A packet: it can hand out references to itself, and owns its bytes.
struct Packet_1412C0FC0
{
    Packet_1412C0FC0* pSelf;               // 0x00
    Counts_1412C0FC0* pSelfCounts;         // 0x08
    Array_1400E8220 tData;                  // 0x10

    __forceinline Packet_1412C0FC0(const char* pData, unsigned int nSize) : pSelf(nullptr), pSelfCounts(nullptr)
    {
        tData.data = nullptr;
        tData.size = 0;
        tData.capacity = 0;
        sub_00000001405D5310(&tData, nSize);
        sub_0000000140208540(&tData, tData.end(), pData, pData + nSize);
    }
};
struct Holder_1412C0FC0 : Counts_1412C0FC0
{
    Packet_1412C0FC0 tObject;              // 0x10

    __forceinline Holder_1412C0FC0(const char* pData, unsigned int nSize) : tObject(pData, nSize) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400786B0
    void Destroy() override;   // 0x00000001412C24A0
    void DeleteThis() override;   // 0x00000001400785D0
};
struct AllocatorSlots_1412C0FC0
{
    void* pSlot0;
    void* (*Allocate)(IAllocator* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
__forceinline void* Allocate_1412C0FC0(IAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment)
{
    return (*(AllocatorSlots_1412C0FC0**)pAllocator)->Allocate(pAllocator, nSize, nAlignment);
}
__forceinline Holder_1412C0FC0* MakeHolder_1412C0FC0(const char* const& pData, const unsigned int& nSize)
{
    void* pMemory = Allocate_1412C0FC0(GetAllocator(), sizeof(Holder_1412C0FC0), 16);
    return pMemory ? new (pMemory) Holder_1412C0FC0(pData, nSize) : nullptr;
}
struct Handle_14089E520
{
    Packet_1412C0FC0* pObject;             // 0x00
    Counts_1412C0FC0* pCounts;             // 0x08

    __forceinline Handle_14089E520(Packet_1412C0FC0* p, Counts_1412C0FC0* c) : pObject(p), pCounts(c)
    {
        if (p)
        {
            if (c)
                c->AddWeak();
            Counts_1412C0FC0* pOld = p->pSelfCounts;
            p->pSelf = p;
            p->pSelfCounts = c;
            if (pOld)
                pOld->ReleaseWeak();
        }
    }
};
struct Queue_1412BFF40;
struct Map_1412C2E20
{
    Queue_1412BFF40* Get(const unsigned long long& nKey);   // 0x00000001412C2E20
};
struct Queue_1412BFF40
{
    void Push(const Handle_14089E520& tValue);   // 0x00000001412BFF40
};
struct Bytes_1412C0FC0
{
    const char* pData;                      // 0x00
    void* p08;                              // 0x08
    unsigned int nSize;                     // 0x10
};
struct Channel_1412C0FC0
{
    char pad000[0x138];
    Map_1412C2E20 tQueues;                  // 0x138
    char pad139[0x180 - 0x139];
    Mutex_1412C0FC0 tMutex;                // 0x180

    void OnReceived(unsigned long long nConnection, const Bytes_1412C0FC0& tBytes);
};
// Puts a received packet into its connection's queue.
// 0x00000001412C0FC0
void Channel_1412C0FC0::OnReceived(unsigned long long nConnection, const Bytes_1412C0FC0& tBytes)
{
    if (nConnection == 0)
    {
        LOG_ERROR_1412C0FC0 << "Received incoming packets but without an associated connection. This is unexpected and the packets will be dropped.";
        return;
    }
    tMutex.Lock();
    {
        Queue_1412BFF40* pQueue = tQueues.Get(nConnection);
        unsigned int nSize = tBytes.nSize;
        const char* pData = tBytes.pData;
        Holder_1412C0FC0* pHolder = MakeHolder_1412C0FC0(pData, nSize);
        Handle_14089E520 tPacket(&pHolder->tObject, pHolder);
        pQueue->Push(*(const Handle_14089E520*)(&tPacket));
        // non-original: the release is written out; the original's reference releases from its registers here
        if (pHolder)
            pHolder->Release();
    }
    tMutex.Unlock();
}


