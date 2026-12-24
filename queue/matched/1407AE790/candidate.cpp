extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedDecrement(long volatile* Addend);
#pragma intrinsic(_InterlockedDecrement)

struct Shared_1407AE790
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;            // 0x08
};

struct Network_14074FB60
{
    char unk0x00[0x10];
    void* pClient;                          // 0x10
};
extern Network_14074FB60* g_0000000141CFB088;   // 0x0000000141CFB088

struct Atomic_1407AE790
{
    long volatile nValue;
    long operator--() { long nOld = _InterlockedExchangeAdd(&nValue, -1); return nOld + -1; }
};

struct Object_1407AE790;
struct Value_1407AB440;
Value_1407AB440* sub_00000001407AB440(Value_1407AB440* p,const Value_1407AB440* q);   // 0x00000001407AB440
void sub_00000001407AE410(Object_1407AE790* pObject);     // 0x00000001407AE410

struct Object_1407AE790
{
    virtual void Slot0();
    virtual void Delete();
    Atomic_1407AE790 tRefs;         // 0x08
    char unk0x0C[0x60 - 0x0C];
    char aState[0x2B0 - 0x60];      // 0x60
    Shared_1407AE790* pShared;      // 0x2B0
};

// Copies the shared block's state back, drops the shared block, runs the follow-up while a network client exists,
// and releases this object's own reference.
// 0x00000001407AE790
void sub_00000001407AE790(Object_1407AE790* pThis)
{
    sub_00000001407AB440((Value_1407AB440*)pThis->aState, (const Value_1407AB440*)((char*)pThis->pShared + 0x68));
    Shared_1407AE790* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        pShared->Destroy(1);
    Network_14074FB60* pNetwork = g_0000000141CFB088;
    pThis->pShared = 0;
    if (pNetwork && pNetwork->pClient)
        sub_00000001407AE410(pThis);
    if (--pThis->tRefs == 0)
        pThis->Delete();
}
