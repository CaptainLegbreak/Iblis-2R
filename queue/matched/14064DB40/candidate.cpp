struct _RTL_SRWLOCK { void* Ptr; };

extern "C" __declspec(dllimport) unsigned char TryAcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

// std::unique_lock(m, std::try_to_lock).
struct TryLock_14064DB40
{
    _RTL_SRWLOCK* pLock;
    bool bOwned;

    explicit TryLock_14064DB40(_RTL_SRWLOCK* p) : pLock(p), bOwned(TryAcquireSRWLockExclusive(p) == 1) {}
    ~TryLock_14064DB40()
    {
        if (bOwned)
            ReleaseSRWLockExclusive(pLock);
    }
};

struct Target_14064DB40;
struct Service_14064DB40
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
    virtual bool Check(Target_14064DB40** ppTarget);   // 0x1B0
};

// A reference to the service, as the getter returns it.
struct ServiceRef_14064A980
{
    Service_14064DB40* pService;            // 0x00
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

struct Guarded_14064DB40
{
    _RTL_SRWLOCK tOuter;                    // 0x00
    _RTL_SRWLOCK tInner;                    // 0x08
    Target_14064DB40* pTarget;              // 0x10
    char pad18[0x64 - 0x18];
    bool bDefault;                          // 0x64
};

struct Owner_14064DB40
{
    Guarded_14064DB40* pGuarded;            // 0x00

    bool sub_000000014064DB40();
};

// Without blocking: true when either lock is busy or the service is gone; with no target, the stored default;
// otherwise what the service says about the target.
// 0x000000014064DB40
bool Owner_14064DB40::sub_000000014064DB40()
{
    Guarded_14064DB40* p = pGuarded;
    if (!p)
        return false;
    TryLock_14064DB40 tOuter(&p->tOuter);
    if (!tOuter.bOwned)
        return true;
    TryLock_14064DB40 tInner(&p->tInner);
    if (!tInner.bOwned)
        return true;
    if (!p->pTarget)
        return p->bDefault;
    OptionalService_14064A980 tService;
    sub_000000014064A980(&tService);
    bool bResult;
    if (!tService.bEngaged)
        bResult = true;
    else
    {
        bResult = tService.tValue.pService->Check(&p->pTarget);
        if (tService.bEngaged)
            sub_000000014064A2D0(reinterpret_cast<Owner_000000014064A2D0*>(&tService));
    }
    tService.bEngaged = false;
    return bResult;
}
