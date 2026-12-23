#include <new>
#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Lock_141370F20
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_141370F20
{
    Lock_141370F20* p;

    Guard_141370F20(Lock_141370F20* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_141370F20() { p->Leave(); }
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
    void sub_0000000141401BC0(void* pTarget, Payload_1413832F0& tHandler);   // 0x0000000141401BC0

    char unk0x00[0x28];
};

struct Target_141370F20
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_141370F20
{
    unsigned long long aWords[5];           // 0x00

    ~Callback_141370F20()
    {
        Target_141370F20* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_141370F20*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_141370F20*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Group_141370F20
{
    char unk0x00[0x14];
    bool bOpen;                             // 0x14
};
struct Node_141370F20
{
    Node_141370F20* pNext;                 // 0x00
    unsigned long long nKey;                // 0x08
    Group_141370F20* pGroup;               // 0x10
};
struct Iterator_141371730
{
    struct Node_141370F20* pNode;             // 0x00
    void* pBucket;                          // 0x08
    void* pBucketsEnd;                      // 0x10
};
struct Map_141371730
{
    Iterator_141371730 sub_0000000141371730(unsigned long long nKey);   // 0x0000000141371730
};
struct Listener_141370F20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Failed(unsigned long long nContext, unsigned long long nError, const char* pText);
};
struct Service_141370F20
{
    char unk0x00[8];
    Client_1413B4CD0 tClient;               // 0x08
    Listener_141370F20 tListener;          // 0x30
    char unk0x38[0x68 - 0x38];
    bool bReady;                            // 0x68
    char unk0x69[7];
    Map_141371730 tMap;                     // 0x70

    Node_141370F20* Find(unsigned long long nKey)
    {
        Iterator_141371730 tFound = tMap.sub_0000000141371730(nKey);
        return tFound.pNode;
    }
    Lock_141370F20* GetLock() { return *reinterpret_cast<Lock_141370F20**>(reinterpret_cast<char*>(this) + 0x28); }
};
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
struct Text_141370F20
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_141370F20() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    ~Text_141370F20()
    {
        if ((long long)nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
struct RepeatedPtrField_141370F20
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    RepeatedPtrField_141370F20() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
    ~RepeatedPtrField_141370F20() { sub_0000000140724520(reinterpret_cast<Array_140724520*>(this)); }
};
struct Message_141372600;
struct RepeatedPtrField_141372600;
Message_141372600* sub_0000000141372600(RepeatedPtrField_141372600* pField);   // 0x0000000141372600
struct Object_14151BF90;
void sub_000000014136DF90(Object_14151BF90* pThis, const char* pValue);   // 0x000000014136DF90
struct Writer_1414F1ED0;
void sub_000000014136E050(Writer_1414F1ED0* pThis, const char* pValue);   // 0x000000014136E050
struct Base_141370F20
{
    virtual void Slot0();   // 0x0000000140711E00

    ~Base_141370F20() {}
};
struct Request_141370F20 : Base_141370F20
{
    Text_141370F20 tUnknownFields;         // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    unsigned long long nKey;                // 0x38
    RepeatedPtrField_141370F20 tItems;     // 0x40

    Request_141370F20()
    {
        nCachedSize = 0;
        nKey = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Request_141370F20() {}
    void Slot0() override;   // 0x000000014140CF40
    void SetKey(unsigned long long n) { aHasBits[0] |= 1; nKey = n; }
    Message_141372600* AddItem() { return sub_0000000141372600(reinterpret_cast<RepeatedPtrField_141372600*>(&tItems)); }
};
struct Item_141370F20
{
    virtual void Slot0();
    virtual const char* GetName();
    virtual const char* GetValue();
};
struct Items_141370F20
{
    virtual void Slot0();
    virtual unsigned short GetCount();
    virtual Item_141370F20** GetItems();
};
struct Bound_141370F20
{
    Service_141370F20* pService;           // 0x00
    unsigned long long nContext;            // 0x08
};
struct ImplBase_141370F20
{
    virtual void DeletingDestructor();   // 0x0000000140322CB0
};
// The callable: its captures behind its vtable.
struct Impl_141370F20 : ImplBase_141370F20, Bound_141370F20
{
    Impl_141370F20(const Bound_141370F20& t) : Bound_141370F20(t) {}
    void DeletingDestructor() override;   // 0x000000014005F330
};
struct Callback2_141370F20 : Callback_141370F20
{
    Callback2_141370F20(const Bound_141370F20& t) { new (aWords) Impl_141370F20(t); }
};

// Sends a list of names and values for an open group, or says why it can't.
// 0x0000000141370F20
void sub_0000000141370F20(Service_141370F20* pService, unsigned long long nContext, unsigned long long nKey, Items_141370F20* pItems)
{
    Service_141370F20*& p = pService;   // inferred: a second name for the parameter keeps its register
    Guard_141370F20 tGuard(p->GetLock());
    if (!p->bReady)
    {
        p->tListener.Failed(nContext, 0x50000000Cull, g_00000001415F6C40);
        return;
    }
    Node_141370F20* pNode = p->Find(nKey);
    if (!pNode)
    {
        p->tListener.Failed(nContext, 0x500000007ull, g_00000001415F6C40);
        return;
    }
    if (!pNode->pGroup->bOpen)
    {
        p->tListener.Failed(nContext, 0x500000019ull, g_00000001415F6C40);
        return;
    }
    Item_141370F20** ppItems = pItems->GetItems();
    Request_141370F20 tRequest;
    tRequest.SetKey(nKey);
    for (unsigned int i = 0; i < pItems->GetCount(); ++i)
    {
        Message_141372600* pItem = tRequest.AddItem();
        sub_000000014136DF90(reinterpret_cast<Object_14151BF90*>(pItem), ppItems[i]->GetName());
        sub_000000014136E050(reinterpret_cast<Writer_1414F1ED0*>(pItem), ppItems[i]->GetValue());
    }
    alignas(16) Bound_141370F20 tBound = {p, nContext};
    p->tClient.sub_0000000141401BC0(&tRequest, reinterpret_cast<Payload_1413832F0&>(static_cast<Callback2_141370F20&&>(Callback2_141370F20(tBound))));
}
