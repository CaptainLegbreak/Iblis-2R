// Clears the target's busy flag; with thread checks enabled it first reads the calling thread's id.

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct ThreadChecker;
extern ThreadChecker* g_0000000141DCE268;   // 0x0000000141DCE268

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
    if (ThreadChecker* pChecker = g_0000000141DCE268)
    {
        GetCurrentThreadId();
    }
    return false;
}

// 0x00000001412C6D60
void sub_00000001412C6D60(Object* pObject)
{
    Target* pTarget = pObject->pTarget;
    pTarget->bBusy = CheckThread();
}
