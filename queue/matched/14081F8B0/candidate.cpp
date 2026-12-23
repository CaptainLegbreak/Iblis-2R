extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedDecrement(long volatile* Addend);
#pragma intrinsic(_InterlockedDecrement)

struct Shared_14081F8B0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;            // 0x08
};

struct Network_1407C0350
{
    char unk0x00[0x10];
    void* pClient;                          // 0x10
};
extern Network_1407C0350* g_0000000141DEA290;   // 0x0000000141DEA290

struct Atomic_14081F8B0
{
    long volatile nValue;
    long operator--() { long nOld = _InterlockedExchangeAdd(&nValue, -1); return nOld + -1; }
};

struct Object_14081F8B0;
struct Value_14081C560;
Value_14081C560* sub_000000014081C560(Value_14081C560* p,const Value_14081C560* q);   // 0x000000014081C560
void sub_000000014081F530(Object_14081F8B0* pObject);     // 0x000000014081F530

struct Object_14081F8B0
{
    virtual void Slot0();
    virtual void Delete();
    Atomic_14081F8B0 tRefs;         // 0x08
    char unk0x0C[0x60 - 0x0C];
    char aState[0x2B0 - 0x60];      // 0x60
    Shared_14081F8B0* pShared;      // 0x2B0
};

// Copies the shared block's state back, drops the shared block, runs the follow-up while a network client exists,
// and releases this object's own reference.
// 0x000000014081F8B0
void sub_000000014081F8B0(Object_14081F8B0* pThis)
{
    sub_000000014081C560((Value_14081C560*)pThis->aState, (const Value_14081C560*)((char*)pThis->pShared + 0x68));
    Shared_14081F8B0* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        pShared->Destroy(1);
    Network_1407C0350* pNetwork = g_0000000141DEA290;
    pThis->pShared = 0;
    if (pNetwork && pNetwork->pClient)
        sub_000000014081F530(pThis);
    if (--pThis->tRefs == 0)
        pThis->Delete();
}
