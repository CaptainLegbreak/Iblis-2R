#include <atomic>
#include <intrin.h>
extern "C" void _mm_pause(void);
#pragma intrinsic(_mm_pause, _InterlockedCompareExchange64, _InterlockedExchangeAdd, _InterlockedExchangeAdd64)

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);

// A lock that many can read under or one can write under: 0 is free, a writer leaves its thread id plus one, each reader takes one off.
// A thread that already writes passes straight through; others spin, sleeping a moment every so often.
struct ReadGuard_140AD6DB0
{
    std::atomic<long long>* pLock;                // 0x00

    explicit ReadGuard_140AD6DB0(std::atomic<long long>* pTarget)
    {
        std::atomic<long long>* pHeld = nullptr;
        long long nSeen = 0;
        int nSpins;
        if (!pTarget->compare_exchange_strong(nSeen, -1))
        {
            if (nSeen > 0)
            {
                if (nSeen != (long long)((unsigned long long)GetCurrentThreadId() + 1))
                    goto writing;
                goto out;
            }
reading:
            do
            {
                if (pTarget->compare_exchange_strong(nSeen, nSeen - 1))
                    goto done;
            } while (nSeen <= 0);
writing:
            nSpins = 1000;
            do
            {
                if (--nSpins <= 0)
                {
                    Sleep(0);
                    nSpins += 100000;
                }
                _mm_pause();
                nSeen = 0;
                if (pTarget->compare_exchange_strong(nSeen, -1))
                    goto done;
            } while (nSeen > 0);
            goto reading;
        }
done:
        pHeld = pTarget;
out:
        pLock = pHeld;
    }
    ~ReadGuard_140AD6DB0()
    {
        if (pLock)
            pLock->fetch_add(1);
    }
};

struct Cache_140ACFCA0;
void sub_0000000140AC9E80(void* pData, unsigned int nSize, unsigned long long nOffset, Cache_140ACFCA0* pCache, const unsigned char* pKey);   // 0x0000000140AC9E80

struct Client_140AD6DB0
{
    char a000[0x838];
    char aCache[0x55];                      // 0x838
    bool bCache;                            // 0x88D

    Cache_140ACFCA0* GetCache() { return bCache ? (Cache_140ACFCA0*)aCache : nullptr; }
};
struct Block_140AD6DB0
{
    char a00[0x28];
    unsigned char aKey[0x20];               // 0x28
    unsigned long long nOffset;             // 0x48
};
typedef bool (*Receiver_140AD6DB0)(void* pUser, unsigned int nFile, const void* pData, unsigned int nSize, unsigned int nOffset);

inline int Down(long volatile* p)
{
    int n = _InterlockedExchangeAdd(p, -1);
    return --n;
}
struct Count { int n; };
static bool Left(int n) { return n == 0; }
inline bool DownIsLast(long volatile* p) { return Down(p) == 0; }

class Request_140AD6DB0
{
public:
    virtual void Slot0();
    virtual void Destroy();                 // +0x08

    std::atomic<int> nRefs;                 // 0x08
    Client_140AD6DB0* pClient;              // 0x10
    char a18[0x32 - 0x18];
    std::atomic<bool> bCancelled;           // 0x32
    char a33[5];
    std::atomic<long long> nLock;                // 0x38

    void AddRef() { _InterlockedExchangeAdd((long volatile*)&nRefs, 1); }
    void Release()
    {
        const Count tLeft = { nRefs.fetch_sub(1) - 1 };
        if (tLeft.n == 0)
            Destroy();
    }
};
class Sink_140AD6DB0
{
public:
    virtual bool OnData(const Block_140AD6DB0* pBlock, void* pData, unsigned int nSize);

    char a08[0x28 - 8];
    unsigned int nFile;                     // 0x28
    char a2C[0x68 - 0x2C];
    unsigned int nReceived;                 // 0x68
    Receiver_140AD6DB0 pReceiver;           // 0x70
    void* pUser;                            // 0x78
};
// A request as its reader sees it: what comes in goes to the part behind the request itself.
class ReadRequest_140AD6DB0 : public Request_140AD6DB0, public Sink_140AD6DB0
{
public:
    bool OnData(const Block_140AD6DB0* pBlock, void* pData, unsigned int nSize) override;
};
struct RequestRef_140AD6DB0
{
    Request_140AD6DB0* p;                   // 0x00

    RequestRef_140AD6DB0() : p(nullptr) {}
    RequestRef_140AD6DB0(Request_140AD6DB0* q) : p(q) { if (p) p->AddRef(); }
    ~RequestRef_140AD6DB0()
    {
         
        if (p)
            p->Release();
    }
    RequestRef_140AD6DB0(RequestRef_140AD6DB0&& t) : p(t.p) { t.p = nullptr; }
    void operator=(RequestRef_140AD6DB0&& t) { Request_140AD6DB0* const pOld = p; p = t.p; t.p = pOld; }
    void Swap(RequestRef_140AD6DB0&& t) { Request_140AD6DB0* const pOld = p; p = t.p; t.p = pOld; }
    void Set(Request_140AD6DB0* q) { p = q; if (p) p->AddRef(); }
};
inline bool IsStopped(Request_140AD6DB0* p)
{
    bool bStop;
    RequestRef_140AD6DB0 tRef;
    {
        ReadGuard_140AD6DB0 tGuard(&p->nLock);
        tRef.Set(p);
        bStop = p->bCancelled;
    }
    return bStop;
}

// Takes a piece of a file that came in: keeps it in the cache if there is one, and hands it on. Says whether to go on.
// 0x0000000140AD6DB0
bool ReadRequest_140AD6DB0::OnData(const Block_140AD6DB0* pBlock, void* pData, unsigned int nSize)
{
    Cache_140ACFCA0* const pCache = pClient->GetCache();
    if (pCache)
        sub_0000000140AC9E80(pData, nSize, pBlock->nOffset + nReceived, pCache, pBlock->aKey);
    if (pReceiver && !pReceiver(pUser, nFile, pData, nSize, nReceived))
        return false;
    nReceived += nSize;
    if (IsStopped(this))
        return false;
    return true;
}
