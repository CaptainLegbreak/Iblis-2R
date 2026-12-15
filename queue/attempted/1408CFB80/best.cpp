// 0x00000001408CFB80  hands a counted copy of the shared global at 0x141E4BF48 to 0x14061CB20, then drops the
// global's own reference and clears it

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

// A counted reference; the callee that takes it by value releases it.
struct SharedRef_1408CFB80
{
    Shared_00000001415BB330* pObject;

    SharedRef_1408CFB80(Shared_00000001415BB330* p) : pObject(p)
    {
        if (pObject)
            _InterlockedExchangeAdd16(&pObject->nRefs, 1);
    }
    SharedRef_1408CFB80(const SharedRef_1408CFB80& tOther);
    ~SharedRef_1408CFB80();
};

void sub_000000014061CB20(Context_00000001415BB330* pContext, SharedRef_1408CFB80 tRef);   // 0x000000014061CB20

// 0x00000001408CFB80
void sub_00000001408CFB80()
{
    if (!g_0000000141E4BF48)
        return;
    Context_00000001415BB330* pContext = sub_00000001407C14D0();
    sub_000000014061CB20(pContext, SharedRef_1408CFB80(g_0000000141E4BF48));
    Shared_00000001415BB330* pObject = g_0000000141E4BF48;
    if (pObject && _InterlockedExchangeAdd16(&pObject->nRefs, -1) == 1)
    {
        pObject->Destroy(0);
        sub_00000001407C14D0()->tPool.Release(pObject);
    }
    g_0000000141E4BF48 = 0;
}
