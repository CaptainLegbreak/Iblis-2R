struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Handle_140B1C070
{
    void* pPrev;                                // 0x00
    unsigned long long nNext;                   // 0x08 next link; bit 0 marks the list's end
    char unk0x10[0x10];
    volatile long nRefCount;                    // 0x20
};

extern _RTL_SRWLOCK_STUB g_0000000141E53750;   // 0x0000000141E53750
extern unsigned long long g_0000000141D15F78;   // 0x0000000141D15F78

static __declspec(thread) int g_LastError_140B1C070;

inline int IsEnd_140B1C070(unsigned long long nLink)
{
    return (nLink & 1) || !nLink;
}

inline Handle_140B1C070* Head_140B1C070()
{
    unsigned long long nLink = g_0000000141D15F78;
    return IsEnd_140B1C070(nLink) ? nullptr : (Handle_140B1C070*)nLink;
}

// Looks a handle up in the global handle list and adds a reference to it; an unknown handle sets error 6
// (invalid handle) and returns null.
// 0x0000000140B1C070
Handle_140B1C070* sub_0000000140B1C070(Handle_140B1C070* hHandle)
{
    if (!hHandle)
        return nullptr;
    AcquireSRWLockExclusive(&g_0000000141E53750);
    Handle_140B1C070* pFound = nullptr;
    for (Handle_140B1C070* pNode = Head_140B1C070(); !IsEnd_140B1C070((unsigned long long)pNode);
         pNode = (Handle_140B1C070*)pNode->nNext)
    {
        if (pNode == hHandle)
        {
            pFound = pNode;
            break;
        }
    }
    if (pFound)
    {
        _InterlockedExchangeAdd(&pFound->nRefCount, 1);
        ReleaseSRWLockExclusive(&g_0000000141E53750);
        return pFound;
    }
    ReleaseSRWLockExclusive(&g_0000000141E53750);
    g_LastError_140B1C070 = 6;
    SetLastError(6);
    return pFound;
}
