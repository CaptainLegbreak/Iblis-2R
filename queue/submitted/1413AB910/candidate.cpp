#include <atomic>

struct Sink_1413AB910;

// The shared pointer's control block.
struct RefCount_1413AB910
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

struct WeakPtr_1413AB910
{
    Sink_1413AB910* pObject;                  // 0x00
    RefCount_1413AB910* pRep;       // 0x08
};
struct StrongPtr_1413AB910
{
    Sink_1413AB910* pObject = nullptr;
    RefCount_1413AB910* pRep = nullptr;

    StrongPtr_1413AB910(const WeakPtr_1413AB910& tWeak)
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

    ~StrongPtr_1413AB910()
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

struct Stats_1413AB910
{
    char _unk0x00[0x40];
    Handle_14131F280 tWrites;    // +0x40
    Handle_14131F280 tBytes;     // +0x50
};

struct Owner_1413AB910
{
    char _unk0x00[0x148];
    Stats_1413AB910* pStats;     // +0x148
};

struct Sink_1413AB910
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Write(const char* pText, unsigned long long nLength);   // 0x10
};
struct StringView_1413AB910
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};
struct Stream_1413AB910
{
    Owner_1413AB910* pOwner;                // 0x00
    char _unk0x08[0x78];
    WeakPtr_1413AB910 tSink;                // 0x80

    Stream_1413AB910* sub_00000001413AB910(const StringView_1413AB910& tText);
};

// Writes text to the sink if it is still alive, counting the write and its bytes first.
// 0x00000001413AB910
Stream_1413AB910* Stream_1413AB910::sub_00000001413AB910(const StringView_1413AB910& tText)
{
    StrongPtr_1413AB910 tLocked(tSink);
    if (Sink_1413AB910* pSink = tLocked.pObject)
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
