// A transfer's write callback: unless the transfer was already stopped, adds the byte count to the shared received
// total and hands the bytes to the receiver's sink; when there is no sink or the sink refuses them, marks the transfer
// stopped and returns the abort value.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// std::atomic as the compiler sees it: a plain access and a barrier the compiler may not move memory accesses across.
template<class T> struct Atomic
{
    T tValue;

    __forceinline operator T() const
    {
        _ReadWriteBarrier();
        const T t = tValue;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T operator=(T t)
    {
        _ReadWriteBarrier();
        tValue = t;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T volatile* operator&() { return &tValue; }
    __forceinline T const volatile* operator&() const { return &tValue; }
};
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
extern "C" long long _InterlockedExchangeAdd64(long long volatile* pAddend, long long nValue);
#pragma intrinsic(_InterlockedExchange8)
#pragma intrinsic(_InterlockedExchangeAdd64)

struct Stats_140B44640
{
    char unk0x00[0xD0];
    Atomic<long long> nReceived;           // 0xD0
};

struct ISink_140B44640;

struct Receiver_140B44640
{
    char unk0x00[0x40];
    ISink_140B44640* pSink;                 // 0x40
};

struct ISink_140B44640
{
    virtual bool Write(Receiver_140B44640* pReceiver, const char* pData, unsigned int nSize);
};

struct Transfer_140B44640
{
    char unk0x00[0x08];
    Stats_140B44640* pStats;                // 0x08
    Receiver_140B44640* pReceiver;          // 0x10
    char unk0x18[0x44 - 0x18];
    Atomic<char> bStopped;                 // 0x44
};

// 0x0000000140B44640
unsigned long long sub_0000000140B44640(const char* pData, unsigned long long nSize, unsigned long long nCount, Transfer_140B44640* pTransfer)
{
    if (pTransfer->bStopped)
        return 0x10000000;

    _InterlockedExchangeAdd64(&pTransfer->pStats->nReceived, nCount);

    Receiver_140B44640* pReceiver = pTransfer->pReceiver;
    ISink_140B44640* pSink = pReceiver->pSink;
    if (pSink && pSink->Write(pReceiver, pData, (unsigned int)nCount))
        return nCount;

    _InterlockedExchange8(&pTransfer->bStopped, 1);
    return 0x10000000;
}
