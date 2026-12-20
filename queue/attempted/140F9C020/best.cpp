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
extern int g_0000000141D37F34;   // 0x0000000141D33080

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};

struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// The shared reference's assignment (0x14061D0E0), inlined here.
inline void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared)
{
    Shared_0000000140614050* pOld = pRef->pShared;
    if (pShared == pOld)
    {
        return;
    }
    if (pShared)
    {
        _InterlockedIncrement(&pShared->nRefs);
        pOld = pRef->pShared;
    }
    pRef->pShared = pShared;
    if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
    {
        pOld->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pOld, 0);
        else
            sub_00000001407E3030(pOld, 0);
    }
}

struct Owner_140F9C020;

struct Lock_140F9C020
{
    CRITICAL_SECTION tSection;

    void Enter() { EnterCriticalSection(&tSection); }
    void Leave() { LeaveCriticalSection(&tSection); }
};

struct Handler_140F9C020
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void OnRelease(Owner_140F9C020* pOwner, unsigned int nTypeId, Shared_0000000140614050* pObject);
};

struct Owner_140F9C020
{
    void* pVtbl;                            // 0x00
    Lock_140F9C020 tLock;                   // 0x08
    Handler_140F9C020** ppHandlers;         // 0x30
    unsigned int nHandlers;                 // 0x38

    Handler_140F9C020* GetHandler(unsigned int nTypeId)
    {
        tLock.Enter();
        if (nTypeId < nHandlers)
        {
            Handler_140F9C020* pHandler = ppHandlers[nTypeId];
            tLock.Leave();
            return pHandler;
        }
        tLock.Leave();
        return nullptr;
    }
};

struct Link_140F9C020
{
    SharedRef_0000000140614050 tRef;        // 0x00
    Owner_140F9C020* pOwner;                // 0x08

    void Release();
};

// Tells the owner's handler for this type that the object is being released, then drops the object and the owner.
// 0x0000000140F9C020
void Link_140F9C020::Release()
{
    Shared_0000000140614050* pObject = tRef.pShared;
    if (pObject)
    {
        Owner_140F9C020* pOwner = this->pOwner;
        if (pOwner)
        {
            int nTypeId = g_0000000141D37F34;
            if (nTypeId < 0)
            {
                EnterCriticalSection(&g_0000000141EBB1C0);
                if (g_0000000141D37F34 < 0)
                    g_0000000141D37F34 = ++g_0000000141DEA0C8;
                LeaveCriticalSection(&g_0000000141EBB1C0);
                nTypeId = g_0000000141D37F34;
            }

            Handler_140F9C020* pHandler = pOwner->GetHandler(nTypeId);
            if (pHandler)
                pHandler->OnRelease(pOwner, nTypeId, pObject);
        }
    }

    sub_000000014061D0E0(&tRef, nullptr);
    pOwner = nullptr;
}
