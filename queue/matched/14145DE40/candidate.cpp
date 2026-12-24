struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Token_14145DD10
{
    void* p0;
    void* p8;
};

struct Lockable_14145DD10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Acquire(Token_14145DD10* pToken);
};

struct Scope_14145DD10
{
    void* pOwner;                       // 0x00
    Lockable_14145DD10* pLockable;      // 0x08
    Token_14145DD10 tToken;             // 0x10

    Scope_14145DD10(void* pOwnerIn, Lockable_14145DD10* pLockableIn)
    {
        pOwner = pOwnerIn;
        pLockable = pLockableIn;
        pLockable->Acquire(&tToken);
    }
    Scope_14145DD10::~Scope_14145DD10();   // 0x0000000141456050
};

struct Handler_14145DE40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Handle(void* pFirst, void* pSecond, void* pThird);
};

struct Context_14145DE40
{
    char aUnknown000[0x218];
    Lockable_14145DD10* pLockable;      // 0x218
};

struct Dispatcher_14145DE40
{
    char aUnknown00[0x18];
    Context_14145DE40* pContext;        // 0x18
    char aUnknown20[0x08];
    CRITICAL_SECTION tLock;             // 0x28
    char aUnknown50[0x40];
    Handler_14145DE40* pHandler;        // 0x90
    char aUnknown98[0x80];
    char aOwner[0x10];                  // 0x118

    bool Dispatch(void* pFirst, void* pSecond, void* pThird);
};

// 0x000000014145DE40
bool Dispatcher_14145DE40::Dispatch(void* pFirst, void* pSecond, void* pThird)
{
    Scope_14145DD10 tScope(aOwner, pContext->pLockable);
    EnterCriticalSection(&tLock);
    bool bResult = pHandler->Handle(pFirst, pSecond, pThird);
    LeaveCriticalSection(&tLock);
    return bResult;
}
