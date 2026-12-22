extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct RefCount_140092CC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

// A locked view of a named settings group: the held lock, a shared reference and the group.
struct Handle_140090FE0
{
    _RTL_CRITICAL_SECTION* pLock;       // 0x00
    RefCount_140092CC0* pRep;           // 0x08
    void* pTarget;                      // 0x10

    ~Handle_140090FE0()
    {
        RefCount_140092CC0* pCount = pRep;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

extern bool g_0000000141EC1683;   // 0x0000000141EC1683

void* sub_00000001407CA910();   // 0x00000001407CA910
Handle_140090FE0* sub_00000001407CB8B0(void* pStore, Handle_140090FE0* pOut, int nFlags, const char* szName);   // 0x00000001407CB8B0
void sub_0000000140090F10(Handle_140090FE0* pUnused, Handle_140090FE0* pHandle);   // 0x0000000140090F10
// iblis: differs declared as 140090FE0's unit has it; its own unit's first parameter is a wait time this caller leaves unset

// What the settings callback gets: the open group and the caller's argument.
struct Visit_140092CC0
{
    Handle_140090FE0* pHandle;
    void* pArgument;
};
void sub_0000000140092D70(Visit_140092CC0* pVisit, void* pGroup);   // 0x0000000140092D70

// Opens the "Settings" group under its lock, hands it to the callback with the argument, then unlocks it.
// 0x0000000140092CC0
void sub_0000000140092CC0(void* pArgument)
{
    if (!g_0000000141EC1683)
        return;
    Handle_140090FE0 tHandle;
    Handle_140090FE0* pOpened = sub_00000001407CB8B0(sub_00000001407CA910(), &tHandle, 0, "Settings");
    Visit_140092CC0 tVisit = { &tHandle, pArgument };
    sub_0000000140090F10(pOpened, &tHandle);
    sub_0000000140092D70(&tVisit, tHandle.pTarget);
    LeaveCriticalSection(tHandle.pLock);
}
