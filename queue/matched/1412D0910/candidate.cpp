#include <intrin.h>
#include <new>
#include "D2R/Allocator.h"

// A shared object's reference counts.
struct __declspec(novtable) RefCount_1412D0910
{
    RefCount_1412D0910() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    void AddWeak() { _InterlockedExchangeAdd(&nWeaks, 1); }
    void ReleaseWeak()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            DeleteThis();
    }

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};
struct Client_1412D0910;
struct WeakClient_1412D0910
{
    Client_1412D0910* pObject;                      // 0x00
    RefCount_1412D0910* pRep;                       // 0x08

    WeakClient_1412D0910(Client_1412D0910* p, RefCount_1412D0910* r) : pObject(p), pRep(r)
    {
        if (pRep)
            pRep->AddWeak();
    }
    ~WeakClient_1412D0910()
    {
        if (pRep)
            pRep->ReleaseWeak();
    }
    void Swap(WeakClient_1412D0910& t)
    {
        Client_1412D0910* const p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_1412D0910* const r = pRep;
        pRep = t.pRep;
        t.pRep = r;
    }
};
struct Text_1412D0910
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Name_1412D0910 : String_1400357E0
{
    Name_1412D0910() { pData = aBuffer; nLength = 0; nCapacity = 0x800000000000000Full; *pData = 0; }
    explicit Name_1412D0910(const Text_1412D0910& t) { sub_000000014005CDB0(this, t.pText, t.nLength); }
};
// An empty hash table: one bucket, no memory yet.
struct Table_1412D0910
{
    unsigned long long nBuckets;            // 0x00
    void* pBuckets;                         // 0x08
    unsigned long long nSize;               // 0x10
    unsigned long long nUnk18;              // 0x18
    void* pUnk20;                           // 0x20

    Table_1412D0910() : pBuckets(nullptr), nSize(0), nUnk18(0), pUnk20(nullptr) { nBuckets = 1; }
};
struct Array_1412D0910
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Array_1412D0910() : pData(nullptr), nSize(0), nCapacity(0) {}
};
struct Pair_1412D0910
{
    void* p;
    void* q;
    Pair_1412D0910() : p(nullptr), q(nullptr) {}
};
extern const char g_000000014170D508[];   // 0x000000014170D508
extern const char g_000000014170D5C8[];   // 0x000000014170D5C8
struct IFirst_1412D0910
{
    const void* pVtbl;                      // 0x00
};
struct ISecond_1412D0910
{
    const void* pVtbl;                      // 0x00
};
struct EnableShared_1412D0910
{
    WeakClient_1412D0910 tSelf{ nullptr, nullptr };   // 0x00
};
struct ClientBase_1412D0910 : IFirst_1412D0910, ISecond_1412D0910, EnableShared_1412D0910
{
    ClientBase_1412D0910()
    {
        IFirst_1412D0910::pVtbl = g_000000014170D508;
        ISecond_1412D0910::pVtbl = g_000000014170D5C8;
    }
};
struct Client_1412D0910 : ClientBase_1412D0910
{
    __forceinline Client_1412D0910(void* p1, void* p2, void* p3, const Text_1412D0910& t) : pUnk70(p1), pUnk78(p2), pUnk80(p3), tName(t) {}

    Table_1412D0910 tFirst;                         // 0x20
    Table_1412D0910 tSecond;                        // 0x48
    void* pUnk70;                           // 0x70
    void* pUnk78;                           // 0x78
    void* pUnk80;                           // 0x80
    Name_1412D0910 tName;                           // 0x88
    Array_1412D0910 tItems;                         // 0xB0
    Pair_1412D0910 tShared;                         // 0xC8
    short nUnkD8 = 0;   // 0xD8
    Name_1412D0910 tText;                           // 0xE0
    int nState = 0;                         // 0x108
};
struct Block_1412D0910 : RefCount_1412D0910   // vtable 0x0000000141645AF8
{
    __forceinline Block_1412D0910(void* p1, void* p2, void* p3, const Text_1412D0910& t) : tClient(p1, p2, p3, t) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014006E660
    int GetDeleter() override;    // 0x0000000140078600
    void Destroy() override;      // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0

    Client_1412D0910 tClient;                       // 0x10
};
struct SharedClient_1412D0910
{
    Client_1412D0910* pObject;                      // 0x00
    RefCount_1412D0910* pRep;                       // 0x08

    SharedClient_1412D0910(Client_1412D0910* p, RefCount_1412D0910* r) : pObject(p), pRep(r) {}
    SharedClient_1412D0910(SharedClient_1412D0910&& t) : pObject(t.pObject), pRep(t.pRep) { t.pObject = nullptr; t.pRep = nullptr; }
    ~SharedClient_1412D0910() {}
};

inline void SetSelf(Client_1412D0910* p, RefCount_1412D0910* r)
{
    EnableShared_1412D0910* const pShared = p;
    if (pShared)
        WeakClient_1412D0910(p, r).Swap(pShared->tSelf);
}

// Makes a shared client with its three parts and its name, and lets it know its own shared reference.
// 0x00000001412D0910
SharedClient_1412D0910 sub_00000001412D0910(void* p1, void* p2, void* p3, const Text_1412D0910& tName)
{
    void* const pMemory = GetAllocator()->Allocate(sizeof(Block_1412D0910), 16);
    Block_1412D0910* const pBlock = pMemory ? new (pMemory) Block_1412D0910(p1, p2, p3, tName) : nullptr;
    SharedClient_1412D0910 tClient(&pBlock->tClient, pBlock);
    SetSelf(&pBlock->tClient, pBlock);
    return tClient;
}
