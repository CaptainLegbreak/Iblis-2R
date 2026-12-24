#include <string.h>
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Lock_141370600
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_141370600
{
    Lock_141370600* p;

    Guard_141370600(Lock_141370600* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_141370600() { p->Leave(); }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Payload_1413832F0;
struct Client_1413B4CD0
{
    void sub_0000000141401890(void* pTarget, Payload_1413832F0& tHandler);   // 0x0000000141401890

    char unk0x00[0x28];
};

struct Target_141370600
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_141370600
{
    unsigned long long aWords[5];           // 0x00

    ~Callback_141370600()
    {
        Target_141370600* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_141370600*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_141370600*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Iterator_141371730
{
    struct Node_141370600* pNode;             // 0x00
    void* pBucket;                          // 0x08
    void* pBucketsEnd;                      // 0x10
};
struct Map_141371730
{
    Iterator_141371730 sub_0000000141371730(unsigned long long nKey);   // 0x0000000141371730
};
struct Listener_141370600
{
    virtual void Slot0();
    virtual void Unused();
};
struct Service_141370600
{
    char unk0x00[8];
    Client_1413B4CD0 tClient;               // 0x08
    Listener_141370600 tListener;          // 0x30
    char unk0x38[0x68 - 0x38];
    bool bReady;                            // 0x68
    char unk0x69[7];
    Map_141371730 tMap;                     // 0x70

    Node_141370600* Find(unsigned long long nKey)
    {
        Iterator_141371730 tFound = tMap.sub_0000000141371730(nKey);
        return tFound.pNode;
    }
    Lock_141370600* GetLock() { return *reinterpret_cast<Lock_141370600**>(reinterpret_cast<char*>(this) + 0x28); }
};
struct Group_141370600
{
    char unk0x00[0x14];
    bool bOpen;                             // 0x14
};
struct Node_141370600
{
    Node_141370600* pNext;                 // 0x00
    unsigned long long nKey;                // 0x08
    Group_141370600* pGroup;               // 0x10
};
struct Text_141370600
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_141370600() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    ~Text_141370600()
    {
        if ((long long)nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
extern const char g_00000001417193F0[];   // 0x00000001417193F0
struct Base_141370600
{
    virtual void Slot0();   // 0x0000000140711E00

    ~Base_141370600() {}
};
struct Request_141370600 : Base_141370600
{
    Text_141370600 tUnknownFields;         // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    unsigned long long nKey;                // 0x38
    unsigned long long nMember;             // 0x40

    Request_141370600()
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Request_141370600() {}
    void Slot0() override;   // 0x0000000141409890
    void SetKey(unsigned long long n) { aHasBits[0] |= 1; nKey = n; }
    void SetMember(unsigned long long n) { aHasBits[0] |= 2; nMember = n; }
};
struct Callback2_141370600 : Callback_141370600
{
    Callback2_141370600() { aWords[0] = (unsigned long long)g_00000001417193F0; }
};

// Sends a request about a member of the group that a key names, when that group is open.
// 0x0000000141370600
void sub_0000000141370600(Service_141370600* pService, unsigned long long nKey, unsigned long long nMember)
{
    Guard_141370600 tGuard(pService->GetLock());
    if (!pService->bReady)
        return;
    Node_141370600* pNode = pService->Find(nKey);
    if (!pNode)
        return;
    Group_141370600* pGroup = pNode->pGroup;
    if (!pGroup->bOpen)
        return;
    Request_141370600 tRequest;
    tRequest.SetKey(nKey);
    tRequest.SetMember(nMember);
    pService->tClient.sub_0000000141401890(&tRequest, reinterpret_cast<Payload_1413832F0&>(static_cast<Callback2_141370600&&>(Callback2_141370600())));
}
