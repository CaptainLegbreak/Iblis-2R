// iblis: std:c++17
#include <atomic>
#include <new>

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Client_1413ABEE0
{
    virtual bool IsConnected();
    virtual void Close();
    virtual void Send(const char* pData, unsigned long long nSize);
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual unsigned long long GetPending();
};

// The shared counts of a client.
struct Counts_1413ABEE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    __forceinline bool TryAdd()
    {
        int n;
        do
        {
            n = nUses.load(std::memory_order_relaxed);
            if (n == 0)
                return false;
        } while (!nUses.compare_exchange_strong(n, n + 1));
        return true;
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
struct Weak_1413ABEE0
{
    Client_1413ABEE0* p;                   // 0x00
    Counts_1413ABEE0* pCounts;             // 0x08
};
struct Shared_1413ABEE0
{
    Client_1413ABEE0* p;                   // 0x00
    Counts_1413ABEE0* pCounts;             // 0x08

    __forceinline Shared_1413ABEE0(const Weak_1413ABEE0& t) : p(nullptr), pCounts(t.pCounts)
    {
        if (pCounts)
        {
            if (pCounts->TryAdd())
                p = t.p;
            else
                pCounts = nullptr;
        }
    }
    __forceinline ~Shared_1413ABEE0()
    {
        if (pCounts)
            pCounts->Release();
    }
};
struct Sender_1413ABEE0;
// What the lambda captured.
struct alignas(16) Bound_1413ABEE0
{
    Sender_1413ABEE0* pThis;               // 0x00
    Shared_1413ABEE0* pClient;             // 0x08
};
struct Pair_1413ABEE0 { void* a[2]; };
struct FunctionImplBase
{
    virtual void Destroy(unsigned int nFlags);   // 0x000000014005F330
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* MoveTo(void* pWhere) = 0;
    virtual FunctionImplBase* CopyTo(void* pWhere) const = 0;
    virtual void* GetCallable() = 0;
};
struct Impl_1413ABEE0 : FunctionImplBase
{
    Pair_1413ABEE0 tBound;                // 0x08

    __forceinline Impl_1413ABEE0(const Bound_1413ABEE0& t) : tBound((const Pair_1413ABEE0&)t) {}
    void Destroy(unsigned int nFlags) override;   // 0x000000014005F330
    void Invoke() override;   // 0x00000001413AC3F0
    void GetTypeInfo() override;   // 0x000000014005F2E0
    FunctionImplBase* MoveTo(void* pWhere) override;   // 0x00000001413AC3D0
    FunctionImplBase* CopyTo(void* pWhere) const override;   // 0x00000001413AC3D0
    void* GetCallable() override;   // 0x000000014005F300
};

// Bit 0 set: the callback is on the heap (1 alone: none); clear: it lives in the slot itself.
struct ICallback_1413ABEE0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(int n);
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Slot_1413ABEE0
{
    unsigned long long nValue;
    char aStorage[0x20];

    template <typename F> __forceinline Slot_1413ABEE0(F tFunction) { new (this) Impl_1413ABEE0(static_cast<F&&>(tFunction)); }
    __forceinline ICallback_1413ABEE0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (ICallback_1413ABEE0*)(nValue & ~1ull) : (ICallback_1413ABEE0*)this;
    }
    __forceinline void operator()(int n) { Get()->Invoke(n); }
    __forceinline void Clear()
    {
        ICallback_1413ABEE0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

void sub_00000001413AA030(void* pTarget, char nKind, const char* pData, unsigned long long nSize, Slot_1413ABEE0* pCallback);   // 0x00000001413AA030
// iblis: differs the data and its size, which the other unit has as plain pointers
struct Sender_1413ABEE0
{
    char pad000[0x110];
    Weak_1413ABEE0 tClient;                // 0x110
    void* pSocket;                          // 0x120

    void Send(const StringView& tData);
};
// Sends the data as one binary frame (opcode 2) when the client is still there and connected.
// 0x00000001413ABEE0
void Sender_1413ABEE0::Send(const StringView& tData)
{
    Shared_1413ABEE0 tShared(tClient);
    if (!tShared.p)
        return;
    if (!tShared.p->IsConnected())
    {
        _ReadWriteBarrier();   // non-original: stands for a statement that left no code but kept this exit a block of its own
        return;
    }
    Slot_1413ABEE0 tCallback(Bound_1413ABEE0{ this, &tShared });
    sub_00000001413AA030(pSocket, 2, tData.pData, tData.nSize, &tCallback);
    tCallback.Clear();
}
