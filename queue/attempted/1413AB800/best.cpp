// 0x00000001413AB800  write a string to a stream's sink (if it is still alive and enabled), counting the bytes
#include <intrin.h>
#include <string.h>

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

struct RefCount_1413AB800
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    long nUses;     // +0x08
    long nWeaks;    // +0x0C
};

inline bool IncrefNz_1413AB800(RefCount_1413AB800* pRep)
{
    for (;;)
    {
        long nUses = __iso_volatile_load32(reinterpret_cast<int*>(&pRep->nUses));
        if (nUses == 0)
            return false;
        if (_InterlockedCompareExchange(&pRep->nUses, nUses + 1, nUses) == nUses)
            return true;
    }
}

struct Stream_1413AB800
{
    Owner_1413AB800* pOwner;                  // +0x00
    char _unk0x08[0x78];
    Sink_1413AB800* pSink;                    // +0x80  weak reference
    RefCount_1413AB800* pRep;                 // +0x88
};

// 0x00000001413AB800
Stream_1413AB800* sub_00000001413AB800(Stream_1413AB800* pThis, const char* pText)
{
    RefCount_1413AB800* pRep = pThis->pRep;
    if (!pRep)
        return pThis;
    if (!IncrefNz_1413AB800(pRep))
        return pThis;
    if (Sink_1413AB800* pSink = pThis->pSink)
    {
        unsigned long long nLength = strlen(pText);
        if (pThis->pOwner->pStats)
        {
            pThis->pOwner->pStats->tWrites.Restart();
            pThis->pOwner->pStats->tBytes.Advance(&nLength);
        }
        if (pSink->IsEnabled())
            pSink->Write(pText, nLength);
    }
    if (_InterlockedDecrement(&pRep->nUses) == 0)
    {
        pRep->Destroy();
        if (_InterlockedDecrement(&pRep->nWeaks) == 0)
            pRep->DeleteThis();
    }
    return pThis;
}
