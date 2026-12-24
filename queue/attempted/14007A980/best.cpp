extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

void sub_000000014007A460(int nId);   // 0x000000014007A460

// A move-only handle; releasing it gives the id back.
struct Handle_140078AF0
{
    int nId;    // 0x00

    Handle_140078AF0(Handle_140078AF0&& t) : nId(t.nId) { t.nId = 0; }
    Handle_140078AF0& operator=(Handle_140078AF0&& t)
    {
        int nOld = nId;
        nId = 0;
        sub_000000014007A460(nOld);
        nId = t.nId;
        t.nId = 0;
        return *this;
    }
    ~Handle_140078AF0()
    {
        int nOld = nId;
        nId = 0;
        sub_000000014007A460(nOld);
    }
};

struct Step_14007A980
{
    virtual void Slot0();
    virtual Handle_140078AF0 Run(Handle_140078AF0&& tHandle);   // 0x08
};

// A step's entry: its callable in a tagged small-buffer slot, and whether it is running.
struct Entry_140078AF0
{
    union
    {
        unsigned char bHeap : 1;            // 0x00: the callable lives on the heap
        unsigned long long nCallable;
    };
    unsigned char pad08[0x2C - 0x08];
    bool bRunning;                          // 0x2C

    Step_14007A980* Callable()
    {
        return bHeap ? reinterpret_cast<Step_14007A980*>(nCallable & ~1ull) : reinterpret_cast<Step_14007A980*>(this);
    }
};
Entry_140078AF0* sub_000000014007A5A0(int nId);   // 0x000000014007A5A0
// iblis: differs returns the step's entry, read here, for the handle's id

inline Handle_140078AF0 RunStep(Entry_140078AF0* pEntry, Handle_140078AF0&& tArg)
{
    return pEntry->Callable()->Run(static_cast<Handle_140078AF0&&>(tArg));
}

extern int g_000000014189D3E8;   // 0x000000014189D3E8
extern int g_0000000141C7909C;   // 0x0000000141C7909C

struct Notifier_14007A980
{
    virtual void Slot0();
    virtual void Notify(int nValue);        // 0x08
};
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct State_140759B70;
State_140759B70* sub_0000000140759B70();   // 0x0000000140759B70
void sub_000000014075A470(void* pThis, bool bValue);   // 0x000000014075A470

// Runs the chain of steps from the handle, each step handing over the next, until one is already running or none is
// left; then yields briefly (unless the game state is 5 or 7), signals the manager and returns the last handle.
// 0x000000014007A980
Handle_140078AF0 sub_000000014007A980(Handle_140078AF0 tHandle)
{
    do
    {
        Entry_140078AF0* pEntry = sub_000000014007A5A0(tHandle.nId);
        bool bWasRunning = pEntry->bRunning;
        pEntry->bRunning = !bWasRunning;
        if (bWasRunning)
            break;
        Handle_140078AF0 tNext = RunStep(pEntry, Handle_140078AF0(static_cast<Handle_140078AF0&&>(tHandle)));
        tHandle = static_cast<Handle_140078AF0&&>(tNext);
    } while (tHandle.nId);
    if (!g_000000014189D3E8 && ((g_0000000141C7909C - 5) & ~2))
        Sleep(10);
    (*reinterpret_cast<Notifier_14007A980**>(reinterpret_cast<char*>(sub_0000000140B8B7B0()) + 0x508778))->Notify(1);
    void* pTimer = ((void*)sub_0000000140759B70());
    sub_000000014075A470(pTimer, false);
    return static_cast<Handle_140078AF0&&>(tHandle);
}
