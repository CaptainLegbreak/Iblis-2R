#include <atomic>

struct Sink_14131CAB0;

// The shared pointer's control block.
struct RefCount_14131CAB0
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

struct WeakPtr_14131CAB0
{
    Sink_14131CAB0* pObject;                  // 0x00
    RefCount_14131CAB0* pRep;       // 0x08
};
struct StrongPtr_14131CAB0
{
    Sink_14131CAB0* pObject = nullptr;
    RefCount_14131CAB0* pRep = nullptr;

    StrongPtr_14131CAB0(const WeakPtr_14131CAB0& tWeak)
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

    ~StrongPtr_14131CAB0()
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

struct Stats_14131CAB0
{
    char _unk0x00[0x40];
    Handle_141298CD0 tWrites;    // +0x40
    Handle_141298CD0 tBytes;     // +0x50
};

struct Owner_14131CAB0
{
    char _unk0x00[0x148];
    Stats_14131CAB0* pStats;     // +0x148
};

struct Sink_14131CAB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Write(const char* pText, unsigned long long nLength);   // 0x10
};
struct StringView_14131CAB0
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};
struct Stream_14131CAB0
{
    Owner_14131CAB0* pOwner;                // 0x00
    char _unk0x08[0x78];
    WeakPtr_14131CAB0 tSink;                // 0x80

    Stream_14131CAB0* sub_000000014131CAB0(const StringView_14131CAB0& tText);
};

// Writes text to the sink if it is still alive, counting the write and its bytes first.
// 0x000000014131CAB0
Stream_14131CAB0* Stream_14131CAB0::sub_000000014131CAB0(const StringView_14131CAB0& tText)
{
    StrongPtr_14131CAB0 tLocked(tSink);
    if (Sink_14131CAB0* pSink = tLocked.pObject)
    {
        if (pOwner->pStats)
        {
            pOwner->pStats->tWrites.Restart();
            unsigned long long nBytes = tText.nLength;
            pOwner->pStats->tBytes.Advance(&nBytes);
        }

        pSink->Write(tText.pText, tText.nLength);
    }
    return this;
}
