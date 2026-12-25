// iblis: eh:sc
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock) noexcept(false);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock) noexcept(false);
extern "C" __declspec(dllimport) void SetLastError(unsigned long dwErrCode);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Object_140AA21A0
{
    void* pPrev;                            // 0x00
    Object_140AA21A0* pNext;       // 0x08  bit 0 set: the list's end
    char unk0x10[0x10];
    volatile long nRefs;                    // 0x20
};

struct _RTL_SRWLOCK_STUB;
extern _RTL_SRWLOCK_STUB g_0000000141D643A0;   // 0x0000000141D643A0
extern unsigned long long g_0000000141C2D420;   // 0x0000000141C2D420

static __declspec(thread) int g_LastError_140AA21A0;

inline int IsEnd_140AA21A0(Object_140AA21A0* p)
{
    return ((unsigned long long)p & 1) || !p;
}
inline Object_140AA21A0* Head_140AA21A0()
{
    Object_140AA21A0* p = (*(Object_140AA21A0**)&g_0000000141C2D420);
    return !IsEnd_140AA21A0(p) ? p : nullptr;
}

struct Ref_140AA21A0
{
    Object_140AA21A0* pObject;

    Ref_140AA21A0(Object_140AA21A0* p) : pObject(p) {}
    Ref_140AA21A0(const Ref_140AA21A0& o) : pObject(o.pObject) {}
};

inline Object_140AA21A0* Find_140AA21A0(void* hObject)
{
    AcquireSRWLockExclusive((void**)&g_0000000141D643A0);
    Object_140AA21A0* p = Head_140AA21A0();
    while (!IsEnd_140AA21A0(p))
    {
        Object_140AA21A0* pNext = p->pNext;
    // non-original, no code: an empty loop. It settles where the thread index is loaded; statement orders and locals didn't.
    for (int nOnce = 1; nOnce; --nOnce) {}
        if (p == hObject)
        {
            _InterlockedExchangeAdd(&p->nRefs, 1);
            ReleaseSRWLockExclusive((void**)&g_0000000141D643A0);
            return p;
        }
        p = pNext;
    }
    ReleaseSRWLockExclusive((void**)&g_0000000141D643A0);
    g_LastError_140AA21A0 = 6;
    SetLastError(6);
    return nullptr;
}

// Finds the open object behind a handle and takes a reference on it; without one, error 6 (invalid handle).
// 0x0000000140AA21A0
Object_140AA21A0* sub_0000000140AA21A0(void* hObject)
{
    if (!hObject)
        return nullptr;
    return Find_140AA21A0(hObject);
}
