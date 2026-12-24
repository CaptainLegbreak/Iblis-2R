#include <atomic>

// The game's shared_ptr control block.
struct RefCount_1412A0E80
{
    virtual ~RefCount_1412A0E80();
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

struct Result_1412A0E80;
struct SharedPtr_1412A0E80
{
    Result_1412A0E80* pObject;              // 0x00
    RefCount_1412A0E80* pCount;             // 0x08

    __forceinline SharedPtr_1412A0E80() : pObject(nullptr), pCount(nullptr) {}
    __forceinline ~SharedPtr_1412A0E80() { if (pCount) pCount->Release(); }
    __forceinline void Swap(SharedPtr_1412A0E80& tOther)
    {
        Result_1412A0E80* pOldObject = pObject;
        RefCount_1412A0E80* pOldCount = pCount;
        pObject = tOther.pObject;
        pCount = tOther.pCount;
        tOther.pObject = pOldObject;
        tOther.pCount = pOldCount;
    }
    __forceinline void Reset() { SharedPtr_1412A0E80().Swap(*this); }
};
struct Int_1412A0E80 { int n; };
struct Request_1412A0E80
{
    char unk0x000[8];
    char t008[0x28];                        // 0x008
    char t030[0x78];                        // 0x030
    Int_1412A0E80 n0A8;                               // 0x0A8
    char unk0x0ac[0xD4];
    std::atomic<unsigned long long> v180;                // 0x180
};
void sub_000000014129C5C0(void* pContext, void* p2, void* p3, unsigned long long v4, Int_1412A0E80 n5, SharedPtr_1412A0E80* ppResult);   // 0x000000014129C5C0

struct RequestPtr_1412A0E80
{
    Request_1412A0E80* pObject;             // 0x00
    RefCount_1412A0E80* pCount;             // 0x08

    __forceinline Request_1412A0E80* operator->() const { return pObject; }
    __forceinline Request_1412A0E80& operator*() const { return *pObject; }
    __forceinline bool IsLast() const { return pCount && pCount->nUses.load(std::memory_order_relaxed) == 1; }
};

struct Task_1412A0E80
{
    void* unk0x00;                          // 0x00
    RequestPtr_1412A0E80 tRequest;          // 0x08
    SharedPtr_1412A0E80* ppResult;   // 0x18

    void Run(void* pContext);
};

// 0x00000001412A0E80
void Task_1412A0E80::Run(void* pContext)
{
    if (tRequest.IsLast())
        return;
    ppResult->Reset();
    unsigned long long v = tRequest->v180.load(std::memory_order_relaxed);
    Int_1412A0E80 n = tRequest->n0A8;
    sub_000000014129C5C0(pContext, tRequest->t008, tRequest->t030, v, n, ppResult);
}
