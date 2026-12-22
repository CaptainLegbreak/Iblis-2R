#include <atomic>

// The game's shared_ptr control block.
struct RefCount_141327430
{
    virtual ~RefCount_141327430();
    virtual void Vf1();
    virtual void Destroy();                 // slot 2: destroys the object
    virtual void Delete();                  // slot 3: deletes this block
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    __forceinline bool AddRefLock()
    {
        int nCount = nUses.load(std::memory_order_relaxed);
        while (nCount != 0)
            if (nUses.compare_exchange_weak(nCount, nCount + 1))
                return true;
        return false;
    }
    __forceinline void ReleaseWeak()
    {
        if (nWeaks.fetch_sub(1) - 1 == 0)
            Delete();
    }
    __forceinline void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};

struct Result_141327430;
struct SharedPtr_141327430
{
    Result_141327430* pObject;              // 0x00
    RefCount_141327430* pCount;             // 0x08

    __forceinline SharedPtr_141327430() : pObject(nullptr), pCount(nullptr) {}
    __forceinline ~SharedPtr_141327430() { if (pCount) pCount->Release(); }
    __forceinline void Swap(SharedPtr_141327430& tOther)
    {
        Result_141327430* pOldObject = pObject;
        RefCount_141327430* pOldCount = pCount;
        pObject = tOther.pObject;
        pCount = tOther.pCount;
        tOther.pObject = pOldObject;
        tOther.pCount = pOldCount;
    }
    __forceinline void Reset() { SharedPtr_141327430().Swap(*this); }
};
struct Int_141327430 { int n; };
struct Request_141327430
{
    char unk0x000[8];
    char t008[0x28];                        // 0x008
    char t030[0x78];                        // 0x030
    Int_141327430 n0A8;                               // 0x0A8
    char unk0x0ac[0xD4];
    std::atomic<unsigned long long> v180;                // 0x180
};
void sub_0000000141322B70(void* pContext, void* p2, void* p3, unsigned long long v4, Int_141327430 n5, SharedPtr_141327430* ppResult);   // 0x0000000141322B70

struct RequestPtr_141327430
{
    Request_141327430* pObject;             // 0x00
    RefCount_141327430* pCount;             // 0x08

    __forceinline Request_141327430* operator->() const { return pObject; }
    __forceinline Request_141327430& operator*() const { return *pObject; }
    __forceinline bool IsLast() const { return pCount && pCount->nUses.load(std::memory_order_relaxed) == 1; }
};

struct Task_141327430
{
    void* unk0x00;                          // 0x00
    RequestPtr_141327430 tRequest;          // 0x08
    SharedPtr_141327430* ppResult;   // 0x18

    void Run(void* pContext);
};

// 0x0000000141327430
void Task_141327430::Run(void* pContext)
{
    if (tRequest.IsLast())
        return;
    ppResult->Reset();
    unsigned long long v = tRequest->v180.load(std::memory_order_relaxed);
    Int_141327430 n = tRequest->n0A8;
    sub_0000000141322B70(pContext, tRequest->t008, tRequest->t030, v, n, ppResult);
}
