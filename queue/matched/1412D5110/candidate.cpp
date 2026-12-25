#include <atomic>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

class RefCount_00000001407D5F40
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

struct Owner_14131C420
{
    virtual bool Lock();
    virtual void Unlock();
};
// A counted pointer that doesn't keep its object alive.
struct Weak_1412D5110
{
    Owner_14131C420* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    Weak_1412D5110(const Weak_1412D5110& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            pRep->AddWeak();
    }
    ~Weak_1412D5110()
    {
        if (pRep)
            pRep->ReleaseWeak();
    }
};

struct Shared_1412D5110
{
    Owner_14131C420* pObject;                         // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    explicit Shared_1412D5110(const Weak_1412D5110& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->IncrefNz())
            pObject = nullptr;
    }
    ~Shared_1412D5110()
    {
        if (pRep)
            pRep->Release();
    }
};

struct SharedPtr_1404881F0;
void sub_00000001404881F0(SharedPtr_1404881F0* pThis);   // 0x00000001404881F0
unsigned long long sub_000000014005F000(const char* pText, unsigned long long nTextSize, const char* pNeedle, unsigned long long nStart, unsigned long long nNeedleSize);   // 0x000000014005F000
struct Array_1404AA120;
void sub_00000001404AA120(Array_1404AA120* pA, Array_1404AA120* pB);   // 0x00000001404AA120
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

struct ByteVector_1412D5110
{
    unsigned char* pBegin;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};
struct Socket_1412D5110
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8();
    virtual void Write(void* pContext, const unsigned char* pData, unsigned long long nSize);
};
struct Handshake_1412D5110
{
    char unk0x00[0x20];
    const char* pText;                      // 0x20
    unsigned long long nLength;             // 0x28
};
struct Stream_1412D5110
{
    char unk0x00[0x20];
    Handshake_1412D5110* pHandshake;                       // 0x20
    char unk0x28[8];
    ByteVector_1412D5110 tOut;              // 0x30
    ByteVector_1412D5110 tSending;          // 0x48
    void* pLock;                            // 0x60
    Weak_1412D5110 tOwner;                  // 0x68
    char unk0x78[0x28];
    Socket_1412D5110 tSocket;               // 0xA0
    char unk0xA8[0x39];
    bool bHandshake;                        // 0xE1
    char unk0xE2[6];
    void* pContext;                         // 0xE8
};

// Goes on with a TLS stream: finishes the handshake while the owner can be locked (closing it when the
// answer doesn't hold "-btf"), or swaps the waiting bytes in and
// writes them.
// 0x00000001412D5110
void sub_00000001412D5110(Stream_1412D5110* pStream)
{
    if (pStream->bHandshake)
    {
        pStream->bHandshake = false;
        Shared_1412D5110 tOwner(pStream->tOwner);
        if (tOwner.pObject && tOwner.pObject->Lock())
        {
            tOwner.pObject->Unlock();
            if (sub_000000014005F000(pStream->pHandshake->pText, pStream->pHandshake->nLength, "-btf", 0, 4) == static_cast<unsigned long long>(-1))
                sub_00000001404881F0(reinterpret_cast<SharedPtr_1404881F0*>(&pStream->tOwner));
        }
        return;
    }
    AcquireSRWLockExclusive(&pStream->pLock);
    sub_00000001404AA120(reinterpret_cast<Array_1404AA120*>(&pStream->tOut), reinterpret_cast<Array_1404AA120*>(&pStream->tSending));
    ReleaseSRWLockExclusive(&pStream->pLock);
    pStream->tSocket.Write(pStream->pContext, pStream->tSending.pBegin, pStream->tSending.nSize);
    pStream->tSending.nSize = 0;
}
