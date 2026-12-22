extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedDecrement)

void sub_000000014131F280(void* p);   // 0x000000014131F280
unsigned long long* sub_000000014131F420(void* pHandle, const unsigned long long* pStep);   // 0x000000014131F420
// iblis: differs registered as the member Handle_14131F280::Advance; called here on a raw handle address.

struct RefCount_1413AB910
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();               // 0x10
    virtual void DeleteThis();            // 0x18
    volatile long nUses;                  // 0x08
    volatile long nWeaks;                 // 0x0C

    bool IncrementIfNonZero()
    {
        long nCount;
        do
        {
            nCount = nUses;
            if (nCount == 0)
                return false;
        } while (_InterlockedCompareExchange(&nUses, nCount + 1, nCount) != nCount);
        return true;
    }

    void Release()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            if (_InterlockedDecrement(&nWeaks) == 0)
                DeleteThis();
        }
    }
};

struct Sink_1413AB910
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Write(const char* pText, unsigned long long nLength);   // 0x10
};

struct StringView_1413AB910
{
    const char* pText;                    // 0x00
    unsigned long long nLength;           // 0x08
};

struct Host_1413AB910
{
    char pad000[0x148];
    char* pTimers;                        // 0x148
};

struct Stream_1413AB910
{
    Host_1413AB910* pHost;                // 0x00
    char pad08[0x80 - 0x08];
    Sink_1413AB910* pSink;                // 0x80
    RefCount_1413AB910* pSinkRep;         // 0x88

    Stream_1413AB910* sub_00000001413AB910(StringView_1413AB910 tText);
};

// Writes text to the sink if it is still alive, restarting the host's write timer and adding the length to its
// byte counter first.
// 0x00000001413AB910
Stream_1413AB910* Stream_1413AB910::sub_00000001413AB910(StringView_1413AB910 tText)
{
    RefCount_1413AB910* pRep = pSinkRep;
    if (pRep && pRep->IncrementIfNonZero())
    {
        Sink_1413AB910* pLocked = pSink;
        if (pLocked)
        {
            if (pHost->pTimers)
                sub_000000014131F280(pHost->pTimers + 0x40);
            unsigned long long nLength = tText.nLength;
            sub_000000014131F420(pHost->pTimers + 0x50, &nLength);
            pLocked->Write(tText.pText, tText.nLength);
        }
        pRep->Release();
    }
    return this;
}
