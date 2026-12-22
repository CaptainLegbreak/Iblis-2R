struct _RTL_SRWLOCK { void* Ptr; };

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

// std::lock_guard.
struct Lock_14064E080
{
    _RTL_SRWLOCK* pLock;

    explicit Lock_14064E080(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(p); }
    ~Lock_14064E080() { ReleaseSRWLockExclusive(pLock); }
};

struct Target_14064E080;
struct Service_14064E080
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29();
    virtual void Slot30(); virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34();
    virtual void Slot35(); virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43(); virtual void Slot44();
    virtual void Slot45(); virtual void Slot46(); virtual void Slot47(); virtual void Slot48(); virtual void Slot49();
    virtual void Slot50(); virtual void Slot51(); virtual void Slot52(); virtual void Slot53();
    virtual bool Check(Target_14064E080** ppTarget);   // 0x1B0
    virtual void Slot55(); virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59();
    virtual void Slot60(); virtual void Slot61(); virtual void Slot62(); virtual void Slot63();
    virtual void Get(Target_14064E080** ppTarget, int* pValue, int nArg);   // 0x200
};

// A reference to the service, as the getter returns it.
struct ServiceRef_14064A980
{
    Service_14064E080* pService;            // 0x00
    char aRest[0x18];                       // 0x08
};

// std::optional<ServiceRef>.
struct OptionalService_14064A980
{
    ServiceRef_14064A980 tValue;            // 0x00
    bool bEngaged;                          // 0x20
};

void sub_000000014064A980(OptionalService_14064A980* pResult);   // 0x000000014064A980
struct Owner_000000014064A2D0;
void sub_000000014064A2D0(Owner_000000014064A2D0* pThis);   // 0x000000014064A2D0

struct Guarded_14064E080
{
    _RTL_SRWLOCK tOuter;                    // 0x00
    _RTL_SRWLOCK tInner;                    // 0x08
    Target_14064E080* pTarget;              // 0x10
    char pad18[0x58 - 0x18];
    int nCached;                            // 0x58
    bool bCached;                           // 0x5C
    char pad5D[0x68 - 0x5D];
    int nLast;                              // 0x68
};

struct Owner_14064E080
{
    Guarded_14064E080* pGuarded;            // 0x00

    int sub_000000014064E080();
};

// The cached value when there is one; otherwise asks the service about the target and remembers its answer,
// falling back to the last answer when the service is gone. 0 with no target.
// 0x000000014064E080
int Owner_14064E080::sub_000000014064E080()
{
    Guarded_14064E080* p = pGuarded;
    if (!p)
        return 0;
    Lock_14064E080 tOuter(&p->tOuter);
    if (p->bCached)
        return p->nCached;
    Lock_14064E080 tInner(&p->tInner);
    if (!p->pTarget)
        return 0;
    OptionalService_14064A980 tService;
    sub_000000014064A980(&tService);
    int nResult;
    if (!tService.bEngaged)
        nResult = p->nLast;
    else
    {
        nResult = 0;
        if (p->pTarget && tService.tValue.pService->Check(&p->pTarget))
        {
            int nValue;
            tService.tValue.pService->Get(&p->pTarget, &nValue, 1);
            if (nValue != -2)
            {
                p->nLast = nValue;
                nResult = nValue;
            }
        }
        if (tService.bEngaged)
            sub_000000014064A2D0(reinterpret_cast<Owner_000000014064A2D0*>(&tService));
    }
    tService.bEngaged = false;
    return nResult;
}
