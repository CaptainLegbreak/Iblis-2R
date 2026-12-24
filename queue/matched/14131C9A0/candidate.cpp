#include <atomic>
#include <string.h>

struct Sink_14131C9A0;

// The shared pointer's control block.
struct RefCount_14131C9A0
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

struct WeakPtr_14131C9A0
{
    Sink_14131C9A0* pObject;                  // 0x00
    RefCount_14131C9A0* pRep;       // 0x08
};
struct StrongPtr_14131C9A0
{
    Sink_14131C9A0* pObject = nullptr;
    RefCount_14131C9A0* pRep = nullptr;

    StrongPtr_14131C9A0(const WeakPtr_14131C9A0& tWeak)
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

    ~StrongPtr_14131C9A0()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Handle_141298CD0
{
    unsigned long long n[2];
    unsigned long long* Restart();                                   // 0x0000000141298CD0
    unsigned long long* Advance(const unsigned long long* pStep);    // 0x0000000141298E70
};

struct Stats_14131C9A0
{
    char _unk0x00[0x40];
    Handle_141298CD0 tWrites;    // +0x40
    Handle_141298CD0 tBytes;     // +0x50
};

struct Owner_14131C9A0
{
    char _unk0x00[0x148];
    Stats_14131C9A0* pStats;     // +0x148
};

struct Sink_14131C9A0
{
    virtual bool IsEnabled() = 0;
    virtual void Flush() = 0;
    virtual void Write(const char* pText, unsigned long long nLength) = 0;
};

struct Stream_14131C9A0
{
    Owner_14131C9A0* pOwner;                  // +0x00
    char _unk0x08[0x78];
    WeakPtr_14131C9A0 tSink;                  // +0x80
};

// Writes a string to the stream's sink, if it is still alive and enabled, counting the bytes.
// 0x000000014131C9A0
Stream_14131C9A0* sub_000000014131C9A0(Stream_14131C9A0* pThis, const char* pText)
{
    StrongPtr_14131C9A0 tSink(pThis->tSink);
    if (Sink_14131C9A0* pSink = tSink.pObject)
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
