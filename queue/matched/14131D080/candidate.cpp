// iblis: std:c++17
#include <atomic>
#include <new>

struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Client_14131D080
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
struct Counts_14131D080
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
struct Weak_14131D080
{
    Client_14131D080* p;                   // 0x00
    Counts_14131D080* pCounts;             // 0x08
};
struct Shared_14131D080
{
    Client_14131D080* p;                   // 0x00
    Counts_14131D080* pCounts;             // 0x08

    __forceinline Shared_14131D080(const Weak_14131D080& t) : p(nullptr), pCounts(t.pCounts)
    {
        if (pCounts)
        {
            if (pCounts->TryAdd())
                p = t.p;
            else
                pCounts = nullptr;
        }
    }
    __forceinline ~Shared_14131D080()
    {
        if (pCounts)
            pCounts->Release();
    }
};
struct Sender_14131D080;
// What the lambda captured.
struct alignas(16) Bound_14131D080
{
    Sender_14131D080* pThis;               // 0x00
    Shared_14131D080* pClient;             // 0x08
};
struct Pair_14131D080 { void* a[2]; };
struct FunctionImplBase
{
    virtual void Destroy(unsigned int nFlags);   // 0x000000014005F110
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* MoveTo(void* pWhere) = 0;
    virtual FunctionImplBase* CopyTo(void* pWhere) const = 0;
    virtual void* GetCallable() = 0;
};
struct Impl_14131D080 : FunctionImplBase
{
    Pair_14131D080 tBound;                // 0x08

    __forceinline Impl_14131D080(const Bound_14131D080& t) : tBound((const Pair_14131D080&)t) {}
    void Destroy(unsigned int nFlags) override;   // 0x000000014005F110
    void Invoke() override;   // 0x000000014131D590
    void GetTypeInfo() override;   // 0x000000014005F0C0
    FunctionImplBase* MoveTo(void* pWhere) override;   // 0x000000014131D570
    FunctionImplBase* CopyTo(void* pWhere) const override;   // 0x000000014131D570
    void* GetCallable() override;   // 0x000000014005F0E0
};

// Bit 0 set: the callback is on the heap (1 alone: none); clear: it lives in the slot itself.
struct ICallback_14131D080
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(int n);
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Slot_14131D080
{
    unsigned long long nValue;
    char aStorage[0x20];

    template <typename F> __forceinline Slot_14131D080(F tFunction) { new (this) Impl_14131D080(static_cast<F&&>(tFunction)); }
    __forceinline ICallback_14131D080* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (ICallback_14131D080*)(nValue & ~1ull) : (ICallback_14131D080*)this;
    }
    __forceinline void operator()(int n) { Get()->Invoke(n); }
    __forceinline void Clear()
    {
        ICallback_14131D080* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

void sub_000000014131B2F0(void* pTarget, char nKind, const char* pData, unsigned long long nSize, Slot_14131D080* pCallback);   // 0x000000014131B2F0
// iblis: differs the data and its size, which the other unit has as plain pointers
struct Sender_14131D080
{
    char pad000[0x110];
    Weak_14131D080 tClient;                // 0x110
    void* pSocket;                          // 0x120

    void Send(const StringView& tData);
};

// Sends the data as one binary frame (opcode 2) when the client is still there and connected.
// 0x000000014131D080
void Sender_14131D080::Send(const StringView& tData)
{
    if (Shared_14131D080 tShared{tClient}; tShared.p)
    {
        const bool bOn = tShared.p->IsConnected();
        if (!bOn)
            return;
        Slot_14131D080 tCallback(Bound_14131D080{ this, &tShared });
        sub_000000014131B2F0(pSocket, 2, tData.pData, tData.nSize, &tCallback);
        tCallback.Clear();
    }
}
