typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern CRITICAL_SECTION g_0000000141EBB1C0;   // 0x0000000141EBB1C0
extern int g_0000000141DEA0C8;   // 0x0000000141DEA0C8
extern int g_0000000141D33080;   // 0x0000000141D33080

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};

struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};

void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

struct Owner_1409B2D60;

struct Lock_1409B2D60
{
    CRITICAL_SECTION tSection;

    void Enter() { EnterCriticalSection(&tSection); }
    void Leave() { LeaveCriticalSection(&tSection); }
};

struct Handler_1409B2D60
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void OnRelease(Owner_1409B2D60* pOwner, unsigned int nTypeId, Shared_0000000140614050* pObject);
};

struct Owner_1409B2D60
{
    void* pVtbl;                            // 0x00
    Lock_1409B2D60 tLock;                   // 0x08
    Handler_1409B2D60** ppHandlers;         // 0x30
    unsigned int nHandlers;                 // 0x38

    Handler_1409B2D60* GetHandler(unsigned int nTypeId)
    {
        tLock.Enter();
        if (nTypeId < nHandlers)
        {
            Handler_1409B2D60* pHandler = ppHandlers[nTypeId];
            tLock.Leave();
            return pHandler;
        }
        tLock.Leave();
        return nullptr;
    }
};

struct Link_1409B2D60
{
    SharedRef_0000000140614050 tRef;        // 0x00
    Owner_1409B2D60* pOwner;                // 0x08

    void Release();
};

// Tells the owner's handler for this type that the object is being released, then drops the object and the owner.
// 0x00000001409B2D60
void Link_1409B2D60::Release()
{
    Shared_0000000140614050* pObject = tRef.pShared;
    if (pObject)
    {
        Owner_1409B2D60* pOwner = this->pOwner;
        if (pOwner)
        {
            int nTypeId = g_0000000141D33080;
            if (nTypeId < 0)
            {
                EnterCriticalSection(&g_0000000141EBB1C0);
                if (g_0000000141D33080 < 0)
                    g_0000000141D33080 = ++g_0000000141DEA0C8;
                LeaveCriticalSection(&g_0000000141EBB1C0);
                nTypeId = g_0000000141D33080;
            }

            Handler_1409B2D60* pHandler = pOwner->GetHandler(nTypeId);
            if (pHandler)
                pHandler->OnRelease(pOwner, nTypeId, pObject);
        }
    }

    sub_000000014061D0E0(&tRef, nullptr);
    pOwner = nullptr;
}
