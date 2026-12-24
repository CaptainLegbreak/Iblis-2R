struct SRWLOCK_00000001414508D0
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK_00000001414508D0* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK_00000001414508D0* SRWLock);

struct Duration_00000001414508D0
{
    long long nTicks;
    Duration_00000001414508D0(long long n) : nTicks(n) {}
};

struct Rate_00000001414508D0
{
    double fScale;                          // 0x00
    unsigned long long nCount;              // 0x08
};

struct LockedRate_00000001414508D0
{
    SRWLOCK_00000001414508D0 tLock;         // 0x00
    Rate_00000001414508D0 tRate;            // 0x08
};

struct Clock_00000001414508D0
{
    char aUnk000[0x678];
    LockedRate_00000001414508D0 tRate;      // 0x678

    Duration_00000001414508D0 Get(int nKind);
};

// For kind 2, reads the count and its scale under the lock and returns the scaled count; otherwise zero.
// 0x00000001414508D0
Duration_00000001414508D0 Clock_00000001414508D0::Get(int nKind)
{
    if (nKind == 2)
    {
        LockedRate_00000001414508D0* pLocked = &tRate;
        AcquireSRWLockExclusive(&pLocked->tLock);
        Rate_00000001414508D0 tCopy = pLocked->tRate;
        ReleaseSRWLockExclusive(&pLocked->tLock);
        return Duration_00000001414508D0((long long)((double)tCopy.nCount * tCopy.fScale));
    }
    return Duration_00000001414508D0(0);
}
