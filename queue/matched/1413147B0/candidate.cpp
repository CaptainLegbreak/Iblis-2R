#include <atomic>

struct Sink_1413147B0;

// The shared pointer's control block.
struct RefCount_1413147B0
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

struct WeakPtr_1413147B0
{
    Sink_1413147B0* pObject;                  // 0x00
    RefCount_1413147B0* pRep;       // 0x08
};
struct StrongPtr_1413147B0
{
    Sink_1413147B0* pObject = nullptr;
    RefCount_1413147B0* pRep = nullptr;

    StrongPtr_1413147B0(const WeakPtr_1413147B0& tWeak)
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

    ~StrongPtr_1413147B0()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Handle_141298CD0
{
    unsigned long long n[2];
    unsigned long long* Restart();                                   // 0x0000000141298CD0
    unsigned long long* RestartAt(const unsigned long long* pGeneration);   // 0x0000000141319890
};

struct Stats_1413147B0
{
    char _unk0x00[0x40];
    Handle_141298CD0 tWrites;    // +0x40
    Handle_141298CD0 tBytes;     // +0x50
};

struct Owner_1413147B0
{
    char _unk0x00[0x148];
    Stats_1413147B0* pStats;     // +0x148
};

struct Sink_1413147B0
{
    virtual bool IsEnabled() = 0;
    virtual void Flush() = 0;
    virtual void Write(const char* pText, unsigned long long nLength) = 0;
};

struct Object_141314650
{
    Owner_1413147B0* pOwner;                // 0x00
    WeakPtr_1413147B0 tSink;                // 0x08
};

// Writes a text to the sink, if it is still alive and enabled, counting the bytes.
// 0x00000001413147B0
void sub_00000001413147B0(Object_141314650* pThis, const char* pText, unsigned long long nLength)
{
    StrongPtr_1413147B0 tSink(pThis->tSink);
    if (Sink_1413147B0* pSink = tSink.pObject)
    {
        if (pThis->pOwner->pStats)
        {
            pThis->pOwner->pStats->tWrites.Restart();
            pThis->pOwner->pStats->tBytes.RestartAt(&nLength);
        }
        if (pSink->IsEnabled())
            pSink->Write(pText, nLength);
    }
}
