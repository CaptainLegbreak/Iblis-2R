// iblis: eh:sc
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock) noexcept(false);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock) noexcept(false);
extern "C" __declspec(dllimport) void SetLastError(unsigned long dwErrCode);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Object_140AA2050
{
    void* pPrev;                            // 0x00
    Object_140AA2050* volatile pNext;       // 0x08  bit 0 set: the list's end
    char unk0x10[8];
    volatile long nRefs;                    // 0x18
};

struct _RTL_SRWLOCK_STUB;
extern _RTL_SRWLOCK_STUB g_0000000141D643A8;   // 0x0000000141D643A8
extern unsigned long long g_0000000141C26D98;   // 0x0000000141C26D98

static __declspec(thread) int g_LastError_140AA2050;

inline int IsEnd_140AA2050(Object_140AA2050* p)
{
    return ((unsigned long long)p & 1) || !p;
}
inline Object_140AA2050* Head_140AA2050()
{
    Object_140AA2050* p = (*(Object_140AA2050**)&g_0000000141C26D98);
    return !IsEnd_140AA2050(p) ? p : nullptr;
}

struct Ref_140AA2050
{
    Object_140AA2050* pObject;

    Ref_140AA2050(Object_140AA2050* p) : pObject(p) {}
    Ref_140AA2050(const Ref_140AA2050& o) : pObject(o.pObject) {}
};

inline Object_140AA2050* Find_140AA2050(void* hObject)
{
    AcquireSRWLockExclusive((void**)&g_0000000141D643A8);
    Object_140AA2050* p = Head_140AA2050();
    while (!IsEnd_140AA2050(p))
    {
        Object_140AA2050* pNext = p->pNext;
        if (p == hObject)
        {
            _InterlockedExchangeAdd(&p->nRefs, 1);
            ReleaseSRWLockExclusive((void**)&g_0000000141D643A8);
            return p;
        }
        p = pNext;
    }
    ReleaseSRWLockExclusive((void**)&g_0000000141D643A8);
    g_LastError_140AA2050 = 6;
    SetLastError(6);
    return nullptr;
}

// Finds the open object behind a handle and takes a reference on it; without one, error 6 (invalid handle).
// 0x0000000140AA2050
Ref_140AA2050 sub_0000000140AA2050(void* hObject) noexcept
{
    if (!hObject)
        return Ref_140AA2050(nullptr);
    return Ref_140AA2050(Find_140AA2050(hObject));
}
