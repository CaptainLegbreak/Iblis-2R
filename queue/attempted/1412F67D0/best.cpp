// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141311330() { nSize = 0; pData = aBuffer; nCapacity = 15; bNotOwned = 1; pData[0] = 0; }
    __forceinline Text_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141311330(const Text_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_141311330()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};

struct CountsVirtual
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
};
// Counts the owners of a shared object.
struct Counts
{
    const void* pVtbl;                      // 0x00
    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C

    __forceinline Counts() : nUses(1), nWeaks(1) {}
    __forceinline void Release()
    {
        if (nUses.fetch_add(-1) == 1)
        {
            ((CountsVirtual*)this)->Destroy();
            if (nWeaks.fetch_add(-1) + -1 == 0)
                ((CountsVirtual*)this)->DeleteThis();
        }
    }
};

struct SharedPtr_1400869B0;
SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
struct Object;
struct Shared
{
    Object* pObject;                        // 0x00
    Counts* pCounts;                        // 0x08

    __forceinline ~Shared()
    {
        if (pCounts)
            pCounts->Release();
    }
};
struct Weak
{
    Object* pObject;                        // 0x00
    Counts* pCounts;                        // 0x08

    __forceinline Weak(const Weak& other)
    {
        pObject = other.pObject;
        Counts* const p = other.pCounts;
        pCounts = p;
        if (p)
            p->nWeaks.fetch_add(1);
    }
    ~Weak();
};
struct IMeter
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Count(void* pWhat, int nKind, const char* szName, const char* szDetail);
};
// How to connect.
struct Options
{
    int nFamily;                            // 0x00
    Text_141311330 tHost;                   // 0x08
    int n30;                                // 0x30
    unsigned short n34;                     // 0x34

    __forceinline Options(int n) : nFamily(n), n30(0), n34(0) {}
    Options(const Options& other);
};
struct IFactory
{
    virtual Shared Create(Options tOptions, Weak tOwner);
};
struct Client
{
    char a00[0x30];
    IFactory* pFactory;                     // 0x30
    char a38[0x210 - 0x38];
    IMeter tMeter;                          // 0x210
};
struct OnBindFailed
{
    void* p00;                              // 0x00
    Client* pClient;                       // 0x08
    void*& pWhat;                           // 0x10
    Shared& tSocket;                        // 0x18
    const Weak& tOwner;                     // 0x20

    void Invoke() const;
};

// Binding failed: counts it and tries a socket of the other kind.
// 0x00000001412F67D0
void OnBindFailed::Invoke() const
{
    ((IMeter*)((char*)pClient + 0x210))->Count(pWhat, 3, "\tFailed. Trying any ", "Bind.Failure");
    sub_00000001400869B0((SharedPtr_1400869B0*)&tSocket, (SharedPtr_1400869B0*)&(const Shared&)pClient->pFactory->Create(Options(2), tOwner));
}
