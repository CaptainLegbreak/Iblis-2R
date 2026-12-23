extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

void sub_00000001400892B0(int nId);   // 0x00000001400892B0

// A move-only handle; releasing it gives the id back.
struct Handle_140087940
{
    int nId;    // 0x00

    Handle_140087940(Handle_140087940&& t) : nId(t.nId) { t.nId = 0; }
    Handle_140087940& operator=(Handle_140087940&& t)
    {
        int nOld = nId;
        nId = 0;
        sub_00000001400892B0(nOld);
        nId = t.nId;
        t.nId = 0;
        return *this;
    }
    ~Handle_140087940()
    {
        int nOld = nId;
        nId = 0;
        sub_00000001400892B0(nOld);
    }
};

struct Step_140089A40
{
    virtual void Slot0();
    virtual Handle_140087940 Run(Handle_140087940&& tHandle);   // 0x08
};

// A step's entry: its callable in a tagged small-buffer slot, and whether it is running.
struct Entry_140087940
{
    union
    {
        unsigned char bHeap : 1;            // 0x00: the callable lives on the heap
        unsigned long long nCallable;
    };
    unsigned char pad08[0x2C - 0x08];
    bool bRunning;                          // 0x2C

    Step_140089A40* Callable()
    {
        return bHeap ? reinterpret_cast<Step_140089A40*>(nCallable & ~1ull) : reinterpret_cast<Step_140089A40*>(this);
    }
};
Entry_140087940* sub_00000001400893F0(int nId);   // 0x00000001400893F0
// iblis: differs returns the step's entry, read here, for the handle's id

inline Handle_140087940 RunStep(Entry_140087940* pEntry, Handle_140087940&& tArg)
{
    return pEntry->Callable()->Run(static_cast<Handle_140087940&&>(tArg));
}

extern int g_000000014198C3C8;   // 0x000000014198C3C8
extern int g_0000000141D68240;   // 0x0000000141D68240

struct Notifier_140089A40
{
    virtual void Slot0();
    virtual void Notify(int nValue);        // 0x08
};
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct State_1407CA910;
State_1407CA910* sub_00000001407CA910();   // 0x00000001407CA910
void sub_00000001407CB210(void* pThis, bool bValue);   // 0x00000001407CB210

// Runs the chain of steps from the handle, each step handing over the next, until one is already running or none is
// left; then yields briefly (unless the game state is 5 or 7), signals the manager and returns the last handle.
// 0x0000000140089A40
Handle_140087940 sub_0000000140089A40(Handle_140087940 tHandle)
{
    do
    {
        Entry_140087940* pEntry = sub_00000001400893F0(tHandle.nId);
        bool bWasRunning = pEntry->bRunning;
        pEntry->bRunning = !bWasRunning;
        if (bWasRunning)
            break;
        Handle_140087940 tNext = RunStep(pEntry, Handle_140087940(static_cast<Handle_140087940&&>(tHandle)));
        tHandle = static_cast<Handle_140087940&&>(tNext);
    } while (tHandle.nId);
    if (!g_000000014198C3C8 && ((g_0000000141D68240 - 5) & ~2))
        Sleep(10);
    (*reinterpret_cast<Notifier_140089A40**>(reinterpret_cast<char*>(sub_0000000140C062C0()) + 0x508778))->Notify(1);
    void* pTimer = ((void*)sub_00000001407CA910());
    sub_00000001407CB210(pTimer, false);
    return static_cast<Handle_140087940&&>(tHandle);
}
