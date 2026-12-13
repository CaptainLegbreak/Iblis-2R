extern "C" short _InterlockedExchangeAdd16(short volatile* pTarget, short nValue);
#pragma intrinsic(_InterlockedExchangeAdd16)

struct Shared_00000001415BB330
{
    virtual void Destroy(int nFlags);
    char aPad08[0x20];
    short nRefs;                       // 0x28
};

struct Pool_00000001415BB330
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Release(Shared_00000001415BB330* pObject);
};

struct Context_00000001415BB330
{
    char aPad[0x1A8];
    Pool_00000001415BB330 tPool;       // 0x1A8
};

Context_00000001415BB330* sub_00000001407C14D0();   // 0x00000001407C14D0
extern Shared_00000001415BB330* g_0000000141E4BF48;   // 0x0000000141E4BF48

// 0x00000001415BB330
void sub_00000001415BB330()
{
    Shared_00000001415BB330* pObject = g_0000000141E4BF48;
    if (pObject && _InterlockedExchangeAdd16(&pObject->nRefs, -1) == 1)
    {
        pObject->Destroy(0);
        sub_00000001407C14D0()->tPool.Release(pObject);
    }
}
