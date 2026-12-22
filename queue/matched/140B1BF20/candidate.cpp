// iblis: eh:sc
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock) noexcept(false);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock) noexcept(false);
extern "C" __declspec(dllimport) void SetLastError(unsigned long dwErrCode);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Object_140B1BF20
{
    void* pPrev;                            // 0x00
    Object_140B1BF20* volatile pNext;       // 0x08  bit 0 set: the list's end
    char unk0x10[8];
    volatile long nRefs;                    // 0x18
};

extern void* g_0000000141E53758;   // 0x0000000141E53758
// iblis: differs this unit's own types for the same values
extern Object_140B1BF20* g_0000000141D14F48;   // 0x0000000141D14F48
// iblis: differs this unit's own types for the same values

static __declspec(thread) int g_LastError_140B1BF20;

inline int IsEnd_140B1BF20(Object_140B1BF20* p)
{
    return ((unsigned long long)p & 1) || !p;
}
inline Object_140B1BF20* Head_140B1BF20()
{
    Object_140B1BF20* p = g_0000000141D14F48;
    return !IsEnd_140B1BF20(p) ? p : nullptr;
}

struct Ref_140B1BF20
{
    Object_140B1BF20* pObject;

    Ref_140B1BF20(Object_140B1BF20* p) : pObject(p) {}
    Ref_140B1BF20(const Ref_140B1BF20& o) : pObject(o.pObject) {}
};

inline Object_140B1BF20* Find_140B1BF20(void* hObject)
{
    AcquireSRWLockExclusive(&g_0000000141E53758);
    Object_140B1BF20* p = Head_140B1BF20();
    while (!IsEnd_140B1BF20(p))
    {
        Object_140B1BF20* pNext = p->pNext;
        if (p == hObject)
        {
            _InterlockedExchangeAdd(&p->nRefs, 1);
            ReleaseSRWLockExclusive(&g_0000000141E53758);
            return p;
        }
        p = pNext;
    }
    ReleaseSRWLockExclusive(&g_0000000141E53758);
    g_LastError_140B1BF20 = 6;
    SetLastError(6);
    return nullptr;
}

// Finds the open object behind a handle and takes a reference on it; without one, error 6 (invalid handle).
// 0x0000000140B1BF20
Ref_140B1BF20 sub_0000000140B1BF20(void* hObject) noexcept
{
    if (!hObject)
        return Ref_140B1BF20(nullptr);
    return Ref_140B1BF20(Find_140B1BF20(hObject));
}
