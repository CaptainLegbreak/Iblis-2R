struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

struct IClock_1414EC3D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void GetTime(void* pOutTime);
};

struct ITarget_1414EC3D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool Virtual3(void* pArg2, void* pArg3);
};

struct Context_1414EC3D0
{
    char aPad000[0x218];
    IClock_1414EC3D0* pClock;   // +0x218
};

struct Obj_1414EC3D0
{
    char aPad000[0x18];
    Context_1414EC3D0* pContext;    // +0x18
    char aPad020[0x08];
    char aLock[0x68];               // +0x28
    ITarget_1414EC3D0* pTarget;     // +0x90
    char aPad098[0x80];
    char aStat[0x10];               // +0x118
};

struct ScopedTimer_1414EC3D0
{
    void* pStat;                // +0x00
    IClock_1414EC3D0* pClock;   // +0x08
    long long nTime0;           // +0x10
    long long nTime1;           // +0x18

    ScopedTimer_1414EC3D0(void* pInStat, IClock_1414EC3D0* pInClock)
        : pStat(pInStat)
        , pClock(pInClock)
    {
        pClock->GetTime(&nTime0);
    }

    ~ScopedTimer_1414EC3D0();   // 0x00000001414E4680
};

// 0x00000001414EC3D0
bool sub_00000001414EC3D0(Obj_1414EC3D0* pThis, void* pArg2, void* pArg3)
{
    ScopedTimer_1414EC3D0 tTimer(pThis->aStat, pThis->pContext->pClock);
    _RTL_CRITICAL_SECTION* pLock = reinterpret_cast<_RTL_CRITICAL_SECTION*>(pThis->aLock);
    EnterCriticalSection(pLock);
    bool bResult = pThis->pTarget->Virtual3(pArg2, pArg3);
    LeaveCriticalSection(pLock);
    return bResult;
}
