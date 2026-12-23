#include <atomic>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    __forceinline bool Lock()
    {
        std::atomic<long>& a = *reinterpret_cast<std::atomic<long>*>(const_cast<long*>(&nUses));
        long n;
        do
        {
            n = a.load(std::memory_order_relaxed);
            if (n == 0)
                return false;
        } while (!a.compare_exchange_strong(n, n + 1));
        return true;
    }
    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    void AddWeak() { _InterlockedExchangeAdd(&nWeaks, 1); }
    void ReleaseWeak()
    {
        const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};

struct Owner_1413AB280
{
    virtual bool Lock();
    virtual void Unlock();
};
// A counted pointer that doesn't keep its object alive.
struct Weak_14135FE90
{
    Owner_1413AB280* pObject;                          // 0x00
    RefCount_0000000140847080* pRep;        // 0x08

    Weak_14135FE90(const Weak_14135FE90& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            pRep->AddWeak();
    }
    ~Weak_14135FE90()
    {
        if (pRep)
            pRep->ReleaseWeak();
    }
};

struct Shared_14135FE90
{
    Owner_1413AB280* pObject;                         // 0x00
    RefCount_0000000140847080* pRep;        // 0x08

    explicit Shared_14135FE90(const Weak_14135FE90& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->IncrefNz())
            pObject = nullptr;
    }
    ~Shared_14135FE90()
    {
        if (pRep)
            pRep->Release();
    }
};

struct SharedPtr_1404D4910;
void sub_00000001404D4910(SharedPtr_1404D4910* pThis);   // 0x00000001404D4910
bool sub_000000014135A490(void* pHandshake);   // 0x000000014135A490
struct Buffer;
void sub_00000001405183D0(Buffer* pA, Buffer* pB);   // 0x00000001405183D0
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

struct ByteVector_14135FE90
{
    unsigned char* pBegin;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};
struct Socket_14135FE90
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8();
    virtual void Write(void* pContext, const unsigned char* pData, unsigned long long nSize);
};
struct Stream_14135FE90
{
    char unk0x00[0x20];
    void* pHandshake;                       // 0x20
    char unk0x28[8];
    ByteVector_14135FE90 tOut;              // 0x30
    ByteVector_14135FE90 tSending;          // 0x48
    void* pLock;                            // 0x60
    Weak_14135FE90 tOwner;                  // 0x68
    char unk0x78[0x28];
    Socket_14135FE90 tSocket;               // 0xA0
    char unk0xA8[0x31];
    bool bHandshake;                        // 0xD9
    char unk0xDA[6];
    void* pContext;                         // 0xE0
};

// Goes on with a TLS stream: finishes the handshake while the owner can be locked, or swaps the waiting bytes in and
// writes them.
// 0x000000014135FE90
void sub_000000014135FE90(Stream_14135FE90* pStream)
{
    if (pStream->bHandshake)
    {
        pStream->bHandshake = false;
        Shared_14135FE90 tOwner(pStream->tOwner);
        if (tOwner.pObject && tOwner.pObject->Lock())
        {
            tOwner.pObject->Unlock();
            if (!sub_000000014135A490(pStream->pHandshake))
                sub_00000001404D4910(reinterpret_cast<SharedPtr_1404D4910*>(&pStream->tOwner));
        }
        return;
    }
    AcquireSRWLockExclusive(&pStream->pLock);
    sub_00000001405183D0(reinterpret_cast<Buffer*>(&pStream->tOut), reinterpret_cast<Buffer*>(&pStream->tSending));
    ReleaseSRWLockExclusive(&pStream->pLock);
    pStream->tSocket.Write(pStream->pContext, pStream->tSending.pBegin, pStream->tSending.nSize);
    pStream->tSending.nSize = 0;
}
