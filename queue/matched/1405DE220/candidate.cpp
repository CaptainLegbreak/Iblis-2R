struct _RTL_SRWLOCK { void* Ptr; };

extern "C" __declspec(dllimport) unsigned char TryAcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

// std::unique_lock(m, std::try_to_lock).
struct TryLock_1405DE220
{
    _RTL_SRWLOCK* pLock;
    bool bOwned;

    explicit TryLock_1405DE220(_RTL_SRWLOCK* p) : pLock(p), bOwned(TryAcquireSRWLockExclusive(p) == 1) {}
    ~TryLock_1405DE220()
    {
        if (bOwned)
            ReleaseSRWLockExclusive(pLock);
    }
};

struct Target_1405DE220;
struct Service_1405DE220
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
    virtual bool Check(Target_1405DE220** ppTarget);   // 0x1B0
};

// A reference to the service, as the getter returns it.
struct ServiceRef_1405DAFD0
{
    Service_1405DE220* pService;            // 0x00
    char aRest[0x18];                       // 0x08
};

// std::optional<ServiceRef>.
struct OptionalService_1405DAFD0
{
    ServiceRef_1405DAFD0 tValue;            // 0x00
    bool bEngaged;                          // 0x20
};

void sub_00000001405DAFD0(OptionalService_1405DAFD0* pResult);   // 0x00000001405DAFD0
struct Owner_00000001405DA920;
void sub_00000001405DA920(Owner_00000001405DA920* pThis);   // 0x00000001405DA920

struct Guarded_1405DE220
{
    _RTL_SRWLOCK tOuter;                    // 0x00
    _RTL_SRWLOCK tInner;                    // 0x08
    Target_1405DE220* pTarget;              // 0x10
    char pad18[0x64 - 0x18];
    bool bDefault;                          // 0x64
};

struct Owner_1405DE220
{
    Guarded_1405DE220* pGuarded;            // 0x00

    bool sub_00000001405DE220();
};

// Without blocking: true when either lock is busy or the service is gone; with no target, the stored default;
// otherwise what the service says about the target.
// 0x00000001405DE220
bool Owner_1405DE220::sub_00000001405DE220()
{
    Guarded_1405DE220* p = pGuarded;
    if (!p)
        return false;
    TryLock_1405DE220 tOuter(&p->tOuter);
    if (!tOuter.bOwned)
        return true;
    TryLock_1405DE220 tInner(&p->tInner);
    if (!tInner.bOwned)
        return true;
    if (!p->pTarget)
        return p->bDefault;
    OptionalService_1405DAFD0 tService;
    sub_00000001405DAFD0(&tService);
    bool bResult;
    if (!tService.bEngaged)
        bResult = true;
    else
    {
        bResult = tService.tValue.pService->Check(&p->pTarget);
        if (tService.bEngaged)
            sub_00000001405DA920(reinterpret_cast<Owner_00000001405DA920*>(&tService));
    }
    tService.bEngaged = false;
    return bResult;
}
