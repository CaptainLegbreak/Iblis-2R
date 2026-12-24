extern "C" short _InterlockedExchangeAdd16(short volatile* pTarget, short nValue);
#pragma intrinsic(_InterlockedExchangeAdd16)

struct Shared_000000014152CB90
{
    virtual void Destroy(int nFlags);
    char aPad08[0x20];
    short nRefs;                       // 0x28
};

struct Pool_000000014152CB90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Release(Shared_000000014152CB90* pObject);
};

struct Global_140750C80
{
    char aPad[0x1A8];
    Pool_000000014152CB90 tPool;       // 0x1A8
};

Global_140750C80* sub_0000000140750C80();   // 0x0000000140750C80
extern Shared_000000014152CB90* g_0000000141D5CCA0;   // 0x0000000141D5CCA0

// 0x000000014152CB90
void sub_000000014152CB90()
{
    Shared_000000014152CB90* pObject = g_0000000141D5CCA0;
    if (pObject && _InterlockedExchangeAdd16(&pObject->nRefs, -1) == 1)
    {
        pObject->Destroy(0);
        sub_0000000140750C80()->tPool.Release(pObject);
    }
}
