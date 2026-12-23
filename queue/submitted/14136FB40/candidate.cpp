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

struct Lock_14136FB40
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_14136FB40
{
    Lock_14136FB40* p;

    Guard_14136FB40(Lock_14136FB40* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_14136FB40() { p->Leave(); }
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
    void sub_0000000141401340(void* pTarget, Payload_1413832F0& tHandler);   // 0x0000000141401340

    char unk0x00[0x28];
};

struct Target_14136FB40
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_14136FB40
{
    unsigned long long aWords[5];           // 0x00

    ~Callback_14136FB40()
    {
        Target_14136FB40* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_14136FB40*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_14136FB40*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Listener_14136FB40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Failed(unsigned long long nContext, unsigned long long nError, const char* pText);
};
struct Service_14136FB40
{
    char unk0x00[8];
    Client_1413B4CD0 tClient;               // 0x08
    Listener_14136FB40 tListener;          // 0x30
    char unk0x38[0x68 - 0x38];
    bool bReady;                            // 0x68
    Lock_14136FB40* GetLock() { return *reinterpret_cast<Lock_14136FB40**>(reinterpret_cast<char*>(this) + 0x28); }
};
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
struct Text_14136FB40
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_14136FB40() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    ~Text_14136FB40()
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
struct RepeatedPtrField_14136FB40
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    RepeatedPtrField_14136FB40() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
    ~RepeatedPtrField_14136FB40() { sub_0000000140724520(reinterpret_cast<Array_140724520*>(this)); }
};
struct Message_141372600;
struct RepeatedPtrField_141372600;
Message_141372600* sub_0000000141372600(RepeatedPtrField_141372600* pField);   // 0x0000000141372600
struct Object_14151BF90;
void sub_000000014136DF90(Object_14151BF90* pThis, const char* pValue);   // 0x000000014136DF90
struct Writer_1414F1ED0;
void sub_000000014136E050(Writer_1414F1ED0* pThis, const char* pValue);   // 0x000000014136E050
extern const char g_00000001417FF2E0_2[];   // 0x00000001417FF2E0
extern const char g_00000001417FF2E0[];   // 0x00000001417FF2E0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct Base_14136FB40
{
    const void* pVtbl;                      // 0x00

    ~Base_14136FB40() { pVtbl = g_000000014176C5F0; }
};
struct Request_14136FB40 : Base_14136FB40
{
    Text_14136FB40 tUnknownFields;         // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    RepeatedPtrField_14136FB40 tItems;     // 0x38
    int nMode;                              // 0x50

    Request_14136FB40()
    {
        pVtbl = g_00000001417FF2E0; nCachedSize = 0; nMode = 0; memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Request_14136FB40() { pVtbl = g_00000001417FF2E0_2; }
    Message_141372600* AddItem() { return sub_0000000141372600(reinterpret_cast<RepeatedPtrField_141372600*>(&tItems)); }
};
struct Item_14136FB40
{
    virtual void Slot0();
    virtual const char* GetName();
    virtual const char* GetValue();
};
struct Items_14136FB40
{
    virtual void Slot0();
    virtual unsigned short GetCount();
    virtual Item_14136FB40** GetItems();
};
struct Bound_14136FB40
{
    Service_14136FB40* pService;           // 0x00
    unsigned long long nContext;            // 0x08
};
struct ImplBase_14136FB40
{
    virtual void DeletingDestructor();   // 0x0000000140322CB0
};
// The callable: its captures behind its vtable.
struct Impl_14136FB40 : ImplBase_14136FB40, Bound_14136FB40
{
    Impl_14136FB40(const Bound_14136FB40& t) : Bound_14136FB40(t) {}
    void DeletingDestructor() override;   // 0x000000014005F330
};
struct Callback2_14136FB40 : Callback_14136FB40
{
    Callback2_14136FB40(const Bound_14136FB40& t) { new (aWords) Impl_14136FB40(t); }
};

// Sends a list of names and values, or says that the service isn't ready.
// 0x000000014136FB40
void sub_000000014136FB40(Service_14136FB40* pService, unsigned long long nContext, Items_14136FB40* pItems)
{
    Guard_14136FB40 tGuard(pService->GetLock());
    if (!pService->bReady)
    {
        pService->tListener.Failed(nContext, 0x50000000Cull, g_00000001415F6C40);
        return;
    }
    Item_14136FB40** ppItems = pItems->GetItems();
    Request_14136FB40 tRequest;
    for (unsigned int i = 0; i < pItems->GetCount(); ++i)
    {
        Message_141372600* pItem = tRequest.AddItem();
        sub_000000014136DF90(reinterpret_cast<Object_14151BF90*>(pItem), ppItems[i]->GetName());
        sub_000000014136E050(reinterpret_cast<Writer_1414F1ED0*>(pItem), ppItems[i]->GetValue());
    }
    alignas(16) Bound_14136FB40 tBound = {pService, nContext};
    pService->tClient.sub_0000000141401340(&tRequest, reinterpret_cast<Payload_1413832F0&>(static_cast<Callback2_14136FB40&&>(Callback2_14136FB40(tBound))));
}
