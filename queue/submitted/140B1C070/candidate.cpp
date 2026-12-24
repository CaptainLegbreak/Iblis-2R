// iblis: eh:sc
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock) noexcept(false);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock) noexcept(false);
extern "C" __declspec(dllimport) void SetLastError(unsigned long dwErrCode);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Object_140B1C070
{
    void* pPrev;                            // 0x00
    Object_140B1C070* volatile pNext;       // 0x08  bit 0 set: the list's end
    char unk0x10[0x10];
    volatile long nRefs;                    // 0x20
};

struct _RTL_SRWLOCK_STUB;
extern _RTL_SRWLOCK_STUB g_0000000141E53750;   // 0x0000000141E53750
extern unsigned long long g_0000000141D15F78;   // 0x0000000141D15F78

static __declspec(thread) int g_LastError_140B1C070;

inline int IsEnd_140B1C070(Object_140B1C070* p)
{
    return ((unsigned long long)p & 1) || !p;
}
inline Object_140B1C070* Head_140B1C070()
{
    Object_140B1C070* p = (*(Object_140B1C070**)&g_0000000141D15F78);
    return !IsEnd_140B1C070(p) ? p : nullptr;
}

struct Ref_140B1C070
{
    Object_140B1C070* pObject;

    Ref_140B1C070(Object_140B1C070* p) : pObject(p) {}
    Ref_140B1C070(const Ref_140B1C070& o) : pObject(o.pObject) {}
};

inline Object_140B1C070* Find_140B1C070(void* hObject)
{
    AcquireSRWLockExclusive((void**)&g_0000000141E53750);
    Object_140B1C070* p = Head_140B1C070();
    while (!IsEnd_140B1C070(p))
    {
        Object_140B1C070* pNext = p->pNext;
        if (p == hObject)
        {
            _InterlockedExchangeAdd(&p->nRefs, 1);
            ReleaseSRWLockExclusive((void**)&g_0000000141E53750);
            return p;
        }
        p = pNext;
    }
    ReleaseSRWLockExclusive((void**)&g_0000000141E53750);
    g_LastError_140B1C070 = 6;
    SetLastError(6);
    return nullptr;
}

// Finds the open object behind a handle and takes a reference on it; without one, error 6 (invalid handle).
// 0x0000000140B1C070
Object_140B1C070* sub_0000000140B1C070(void* hObject)
{
    if (!hObject)
        return nullptr;
    return Find_140B1C070(hObject);
}
