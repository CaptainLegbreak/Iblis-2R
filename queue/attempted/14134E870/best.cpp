// Clears the target's busy flag; with thread checks enabled it first reads the calling thread's id.

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct ThreadChecker;
extern ThreadChecker* g_0000000141EBD620;   // 0x0000000141EBD620

struct Target
{
    unsigned char pad0[0xE0];
    bool bBusy;
};

struct Object
{
    void* pVtbl;
    Target* pTarget;
};

inline bool CheckThread()
{
    if (ThreadChecker* pChecker = g_0000000141EBD620)
    {
        GetCurrentThreadId();
    }
    return false;
}

// 0x000000014134E870
void sub_000000014134E870(Object* pObject)
{
    Target* pTarget = pObject->pTarget;
    pTarget->bBusy = CheckThread();
}
