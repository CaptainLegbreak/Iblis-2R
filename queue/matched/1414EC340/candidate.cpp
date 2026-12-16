struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Token_1414EC340
{
    void* p0;
    void* p8;
};

struct Lockable_1414EC340
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Acquire(Token_1414EC340* pToken);
};

struct Scope_1414EC340
{
    void* pOwner;                       // 0x00
    Lockable_1414EC340* pLockable;      // 0x08
    Token_1414EC340 tToken;             // 0x10

    Scope_1414EC340(void* pOwnerIn, Lockable_1414EC340* pLockableIn)
    {
        pOwner = pOwnerIn;
        pLockable = pLockableIn;
        pLockable->Acquire(&tToken);
    }
    ~Scope_1414EC340();   // 0x00000001414E4680
};

struct Handler_1414EC340
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Handle(void* pEvent);
};

struct Context_1414EC340
{
    char aUnknown000[0x218];
    Lockable_1414EC340* pLockable;      // 0x218
};

struct Dispatcher_1414EC340
{
    char aUnknown00[0x18];
    Context_1414EC340* pContext;        // 0x18
    char aUnknown20[0x08];
    CRITICAL_SECTION tLock;             // 0x28
    char aUnknown50[0x40];
    Handler_1414EC340* pHandler;        // 0x90
    char aUnknown98[0x80];
    char aOwner[0x10];                  // 0x118

    bool Dispatch(void* pEvent);
};

// 0x00000001414EC340
bool Dispatcher_1414EC340::Dispatch(void* pEvent)
{
    Scope_1414EC340 tScope(aOwner, pContext->pLockable);
    EnterCriticalSection(&tLock);
    bool bResult = pHandler->Handle(pEvent);
    LeaveCriticalSection(&tLock);
    return bResult;
}
