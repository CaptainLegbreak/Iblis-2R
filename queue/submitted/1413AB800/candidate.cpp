#include <atomic>
#include <string.h>

struct Sink_1413AB800;

// The shared pointer's control block.
struct RefCount_1413AB800
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;     // 0x08
    std::atomic<int> nWeaks;    // 0x0C

    bool Lock()
    {
        int nCount;
        do
        {
            nCount = nUses.load();
            if (nCount == 0)
                return false;
        } while (!nUses.compare_exchange_strong(nCount, nCount + 1));
        return true;
    }
    void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                DeleteThis();
        }
    }
};

struct WeakPtr_1413AB800
{
    Sink_1413AB800* pObject;                  // 0x00
    RefCount_1413AB800* pRep;       // 0x08
};
struct StrongPtr_1413AB800
{
    Sink_1413AB800* pObject = nullptr;
    RefCount_1413AB800* pRep = nullptr;

    StrongPtr_1413AB800(const WeakPtr_1413AB800& tWeak)
    {
        pRep = tWeak.pRep;
        if (pRep)
        {
            if (pRep->Lock())
                pObject = tWeak.pObject;
            else
                pRep = nullptr;
        }
    }

    ~StrongPtr_1413AB800()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Handle_14131F280
{
    unsigned long long n[2];
    unsigned long long* Restart();                                   // 0x000000014131F280
    unsigned long long* Advance(const unsigned long long* pStep);    // 0x000000014131F420
};

struct Stats_1413AB800
{
    char _unk0x00[0x40];
    Handle_14131F280 tWrites;    // +0x40
    Handle_14131F280 tBytes;     // +0x50
};

struct Owner_1413AB800
{
    char _unk0x00[0x148];
    Stats_1413AB800* pStats;     // +0x148
};

struct Sink_1413AB800
{
    virtual bool IsEnabled() = 0;
    virtual void Flush() = 0;
    virtual void Write(const char* pText, unsigned long long nLength) = 0;
};

struct Stream_1413AB800
{
    Owner_1413AB800* pOwner;                  // +0x00
    char _unk0x08[0x78];
    WeakPtr_1413AB800 tSink;                  // +0x80
};

// Writes a string to the stream's sink, if it is still alive and enabled, counting the bytes.
// 0x00000001413AB800
Stream_1413AB800* sub_00000001413AB800(Stream_1413AB800* pThis, const char* pText)
{
    StrongPtr_1413AB800 tSink(pThis->tSink);
    if (Sink_1413AB800* pSink = tSink.pObject)
    {
        unsigned long long nLength = strlen(pText);
        unsigned long long nBytes = nLength;
        if (pThis->pOwner->pStats)
        {
            pThis->pOwner->pStats->tWrites.Restart();
            pThis->pOwner->pStats->tBytes.Advance(&nBytes);
        }
        if (pSink->IsEnabled())
            pSink->Write(pText, nLength);
    }
    return pThis;
}
